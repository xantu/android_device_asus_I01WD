/*
 * Copyright 2017 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "android.hardware.camera.provider@2.4-service"

#include <android/hardware/camera/provider/2.4/ICameraProvider.h>
#include <binder/ProcessState.h>
#include <dlfcn.h>
#include <signal.h>
#include <hidl/LegacySupport.h>

using android::hardware::defaultPassthroughServiceImplementation;
using android::hardware::camera::provider::V2_4::ICameraProvider;

// The stock ASUS libAsusMotor_hidl.so exports
// int AsusMotor_hidl_process(bool callerWillJoin), which registers
// vendor.asus.motor@1.0::IRotateCameraInterface/default in this process. The
// ASUS camera HAL and MotorService use it to drive the flip camera.
static void startAsusMotorService() {
    void* handle = dlopen("libAsusMotor_hidl.so", RTLD_NOW);
    if (handle == nullptr) {
        ALOGE("Failed to load libAsusMotor_hidl.so: %s", dlerror());
        return;
    }
    auto process = reinterpret_cast<int (*)(bool)>(dlsym(handle, "AsusMotor_hidl_process"));
    if (process == nullptr || process(false) < 0) {
        ALOGE("Create AsusMotor_hidl_process failed in CameraProvider");
    }
}

int main() {
    ALOGI("CameraProvider@2.4 legacy service (I01WD) is starting.");
    // dumpsys media.camera forwards its output fd to the HAL; if the reader
    // closes early (e.g. "dumpsys | head"), a SIGPIPE would kill the provider.
    signal(SIGPIPE, SIG_IGN);

    android::ProcessState::initWithDriver("/dev/vndbinder");

    startAsusMotorService();

    return defaultPassthroughServiceImplementation<ICameraProvider>("legacy/0", /*maxThreads*/ 6);
}
