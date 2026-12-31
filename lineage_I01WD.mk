# SPDX-License-Identifier: Apache-2.0

$(call inherit-product, vendor/lineage/config/common_full_phone.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/updatable_apex.mk)

$(call inherit-product, device/asus/I01WD/device.mk)
$(call inherit-product, device/asus/sm8150-common/omni_common.mk)

# Keep unrelated emulators, tests, and other devices out of this phone's
# global Soong graph. Retain shared Car/Automotive module definitions for
# dependency validation; this product does not package the Car APEX or apps.
PRODUCT_SOURCE_ROOT_DIRS += \
    -device/asus/I01WD/DeviceParts \
    -device/generic \
    -device/generic/car/emulator/vhal_v2_0 \
    -device/google \
    -device/google_car \
    -hardware/interfaces/wifi/netlinkinterceptor/vts \
    -hardware/interfaces/broadcastradio/aidl/default/test \
    -hardware/interfaces/radio/aidl/minradio/minradio-example \
    -frameworks/native/services/automotive \
    -frameworks/opt/tv/tvsystem/services \
    -cts/tests/tests/car \
    -cts/tests/tests/car_permission_tests \
    -packages/services/display_safety \
    -packages/services/Car/car_product/car_ui_portrait/test \
    -packages/apps/Car/systemlibs/scalable-ui-designcompose-lib \
    -packages/apps/Car/SystemUI \
    -packages/services/Car/car_product/distant_display/apps/CarDistantDisplaySystemUI \
    packages/apps/Car/SystemUI/aconfig/Android.bp \
    -platform_testing/Android.bp \
    -platform_testing/libraries/automotive \
    -platform_testing/libraries/sdv \
    -platform_testing/tests/automotive \
    -platform_testing/tests/automotive/display_safety \
    -platform_testing/tests/display/color \
    -platform_testing/tests/display/hcct \
    -platform_testing/tests/display/igt \
    platform_testing/tests/display/igt/Android.bp \
    platform_testing/tests/display/hcct/atest_wrapper \
    platform_testing/tests/display/hcct/utils \
    -platform_testing/tests/sdv \
    -platform_testing/tools/automotive \
    -cts/hostsidetests/car \
    -system/software_defined_vehicle \
    -tools/test/desktop/mobly/tests/display/video_tester \
    -tools/security/fuzzing/system_fuzzers/libwatchdog_perf_service \
    -vendor/asus/Z01R \
    platform_testing/libraries/motion \
    platform_testing/libraries/rdroidtest \
    platform_testing/libraries/sts-common-util/host-side \
    platform_testing/libraries/tradefed-error-prone \
    -system/software_defined_vehicle/sdv_gateway \
    -system/software_defined_vehicle/samples/vhal_proxy \
    -system/software_defined_vehicle/platform/tracing/cpp \
    -system/software_defined_vehicle/platform/tracing/tests \
    platform_testing/libraries/automotive/test_framework \
    system/software_defined_vehicle/platform/Android.bp \
    system/software_defined_vehicle/platform/status/Android.bp \
    system/software_defined_vehicle/platform/tracing/rust \
    hardware/interfaces \
    device/generic/common \
    device/generic/goldfish/Android.bp \
    device/google/cuttlefish/apex/keys \
    device/google/cuttlefish/host/commands/append_squashfs_overlay \
    device/generic/goldfish/build/tools \
    device/generic/trusty

PRODUCT_BRAND := asus
PRODUCT_DEVICE := I01WD
PRODUCT_MANUFACTURER := asus
PRODUCT_MODEL := ASUS_I01WD
PRODUCT_NAME := lineage_I01WD

TARGET_DEVICE := I01WD
PRODUCT_SYSTEM_DEVICE := ASUS_I01WD
PRODUCT_SYSTEM_NAME := WW_I01WD

PRODUCT_SYSTEM_PROPERTIES += \
    ro.crypto.dm_default_key.options_format.version=2 \
    ro.build.product=ZS630KL

# The Xiaomi SM8150 kernel carries the same BPF backports as Lineage's SM8150 devices.
PRODUCT_PRODUCT_PROPERTIES += ro.bpf.kver_override=5.10.239

VENDOR_RELEASE := 11/RKQ1.200710.002/18.0610.2106.156-0:user/release-keys
PRODUCT_BUILD_FINGERPRINT := asus/WW_I01WD/ASUS_I01WD:$(VENDOR_RELEASE)
