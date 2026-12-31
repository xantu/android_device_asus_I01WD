#define LOG_TAG "zs630kl_boot_attempts"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

#include <chrono>
#include <optional>
#include <string>
#include <string_view>
#include <thread>

#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/properties.h>
#include <android-base/unique_fd.h>

namespace {

using android::base::unique_fd;

constexpr char kStateDir[] = "/metadata/watchdog/zs630kl";
constexpr char kRestartLog[] = "framework_restarts";

bool RequestFastboot(const char* reason) {
    LOG(WARNING) << reason << "; requesting fastboot";
    if (!android::base::SetProperty("sys.powerctl", "reboot,bootloader")) {
        LOG(ERROR) << "Fastboot reboot request failed";
        return false;
    }
    return true;
}

bool ClearAttempts(int dir, const std::string& name) {
    if (unlinkat(dir, name.c_str(), 0) < 0 && errno != ENOENT) {
        PLOG(ERROR) << "Cannot remove boot attempt counter";
        return false;
    }
    if (fsync(dir) < 0) {
        PLOG(ERROR) << "Cannot sync cleared boot attempt counter";
        return false;
    }
    return true;
}

bool RecordAttempt(int dir, const std::string& name) {
    if (unlinkat(dir, kRestartLog, 0) < 0 && errno != ENOENT) {
        PLOG(ERROR) << "Cannot reset framework restart log";
        return false;
    }
    unique_fd state(openat(dir, name.c_str(), O_RDONLY | O_CLOEXEC | O_NOFOLLOW));
    std::string count;
    if (state.ok()) {
        if (!android::base::ReadFdToString(state, &count)) {
            PLOG(ERROR) << "Cannot read boot attempt counter";
            return false;
        }
        if (count != "1\n" && count != "2\n") {
            LOG(ERROR) << "Invalid boot attempt counter; starting a new count";
            count.clear();
        }
    } else if (errno != ENOENT) {
        PLOG(ERROR) << "Cannot open boot attempt counter";
        return false;
    }

    if (count == "2\n") {
        // Rearm before requesting fastboot so the next manual boot can retry.
        if (!ClearAttempts(dir, name)) return false;
        return RequestFastboot("Third consecutive incomplete boot attempt");
    }

    const std::string pending = name + ".tmp";
    unique_fd next(openat(dir, pending.c_str(),
                          O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC | O_NOFOLLOW, 0600));
    if (!next.ok() ||
        !android::base::WriteStringToFd(count.empty() ? "1\n" : "2\n", next) ||
        fsync(next) < 0 || renameat(dir, pending.c_str(), dir, name.c_str()) < 0 ||
        fsync(dir) < 0) {
        PLOG(ERROR) << "Cannot persist boot attempt counter";
        return false;
    }
    return true;
}

bool RecordFrameworkRestart(int dir) {
    // Init serializes restart events; append one byte so readers can count them atomically.
    unique_fd state(openat(dir, kRestartLog,
                           O_WRONLY | O_APPEND | O_CREAT | O_CLOEXEC | O_NOFOLLOW, 0600));
    if (!state.ok() || !android::base::WriteStringToFd("1", state)) {
        PLOG(ERROR) << "Cannot record framework restart";
        return false;
    }
    return true;
}

bool WatchFramework(int dir, const std::string& name) {
    using android::base::GetProperty;
    using Clock = std::chrono::steady_clock;
    using namespace std::chrono_literals;

    auto recoveryStarted = Clock::now();
    std::optional<Clock::time_point> readySince;
    bool stable = false;
    off_t previousRestarts = 0;
    off_t stableRestarts = 0;
    while (true) {
        const auto now = Clock::now();
        struct stat state = {};
        if (fstatat(dir, kRestartLog, &state, AT_SYMLINK_NOFOLLOW) < 0 && errno != ENOENT) {
            PLOG(ERROR) << "Cannot read framework restart count";
            return false;
        }
        if (state.st_size - stableRestarts >= 3) {
            return RequestFastboot("Third zygote restart without stable framework");
        }
        const bool ready = state.st_size == previousRestarts &&
                           GetProperty("init.svc.zygote", "") == "running" &&
                           GetProperty("sys.boot_completed", "") == "1" &&
                           GetProperty("init.svc.bootanim", "") == "stopped";
        previousRestarts = state.st_size;
        if (ready) {
            if (!readySince) readySince = now;
            if (!stable && now - *readySince >= 45s) {
                if (!ClearAttempts(dir, name)) return false;
                LOG(INFO) << "Framework stable for 45 seconds; cleared boot attempts";
                stable = true;
                stableRestarts = state.st_size;
            }
        } else {
            readySince.reset();
            if (stable) {
                stable = false;
                recoveryStarted = now;
                LOG(WARNING) << "Framework lost readiness after boot";
            }
        }
        if (!stable && now - recoveryStarted >= 150s) {
            return RequestFastboot("Framework failed to stabilize within 150 seconds");
        }
        std::this_thread::sleep_for(500ms);
    }
}

}  // namespace

int main(int argc, char** argv) {
    const std::string_view mode = argc == 2 ? argv[1] : "";
    if (mode != "record" && mode != "restart" && mode != "watch" && mode != "capture") {
        LOG(ERROR) << "Expected record, restart, watch or capture";
        return 1;
    }
    const std::string slot = android::base::GetProperty("ro.boot.slot_suffix", "");
    if (slot != "_a" && slot != "_b") {
        LOG(ERROR) << "Cannot identify active slot for boot attempt counter";
        return 1;
    }

    if (mode == "capture") {
        const std::string path = std::string(kStateDir) + "/boot" + slot + ".log";
        constexpr char kLogcat[] = "/system/bin/logcat";
        execl(kLogcat, kLogcat, "-b", "main,system,crash,kernel,events", "-v", "threadtime", "-f",
              path.c_str(), "-r", "2048", "-n", "2", static_cast<char*>(nullptr));
        PLOG(ERROR) << "Cannot start boot log capture";
        return 1;
    }

    if (mkdir(kStateDir, 0700) < 0 && errno != EEXIST) {
        PLOG(ERROR) << "Cannot create boot attempt directory";
        return 1;
    }
    unique_fd dir(open(kStateDir, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW));
    if (!dir.ok()) {
        PLOG(ERROR) << "Cannot open boot attempt directory";
        return 1;
    }
    // The directory entry itself must survive even on the first attempt.
    unique_fd parent(open("/metadata/watchdog", O_RDONLY | O_DIRECTORY | O_CLOEXEC));
    if (!parent.ok() || fsync(parent) < 0) {
        PLOG(ERROR) << "Cannot sync boot attempt directory entry";
        return 1;
    }

    const std::string name = "attempts" + slot;
    if (mode == "restart") return RecordFrameworkRestart(dir) ? 0 : 1;
    return (mode == "watch" ? WatchFramework(dir, name) : RecordAttempt(dir, name)) ? 0 : 1;
}
