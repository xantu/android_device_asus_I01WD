# Copyright (C) 2016 The CyanogenMod Project
# Copyright (C) 2019 The OmniRom Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

#
# This file is the build configuration for a full Android
# build for grouper hardware. This cleanly combines a set of
# device-specific aspects (drivers) with a device-agnostic
# product configuration (apps).
#
$(call inherit-product, vendor/asus/I01WD/I01WD-vendor.mk)
$(call inherit-product, vendor/asus/I01WD-blobs/I01WD-blobs-vendor.mk)

# Inherit from asus sm8150-common
$(call inherit-product, device/asus/sm8150-common/common.mk)

# Overlays
DEVICE_PACKAGE_OVERLAYS += \
    $(LOCAL_PATH)/overlay

PRODUCT_PACKAGES += \
    FrameworksResDeviceOverlay \
    SystemUIOverlay \
    TetheringConfigOverlay \
    WifiOverlay \
    framework_compatibility_matrix.5.xml

# Lights
PRODUCT_PACKAGES += \
    android.hardware.light-service.lineage

# Charging control
PRODUCT_PACKAGES += \
    vendor.lineage.health-service.default

# AOSP default HALs (previously shipped as stock blobs)
PRODUCT_PACKAGES += \
    android.hardware.camera.provider@2.4-impl \
    android.hardware.camera.provider@2.4-service_64.I01WD \
    android.hardware.health@2.1-impl \
    android.hardware.health@2.1-service \
    android.hardware.sensors@2.0-service.multihal \
    android.hardware.usb@1.0-service

# Vibrator
$(call inherit-product, vendor/qcom/opensource/vibrator/vibrator-vendor-product.mk)

# Audio
PRODUCT_PACKAGES += \
    android.hardware.bluetooth.audio-impl \
    audio.bluetooth.default \
    android.hardware.soundtrigger@2.1-impl \
    dtsaudiojar \
    AsusDtsAudio

PRODUCT_BOOT_JARS += dtsaudiojar

PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/audio/audio_io_policy.conf:$(TARGET_COPY_OUT_VENDOR)/etc/audio_io_policy.conf \
    $(LOCAL_PATH)/audio/audio_platform_info.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_platform_info.xml \
    $(LOCAL_PATH)/audio/audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_configuration.xml \
    $(LOCAL_PATH)/audio/audio_policy_volumes.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_volumes.xml \
    $(LOCAL_PATH)/audio/mixer_paths_tavil.xml:$(TARGET_COPY_OUT_VENDOR)/etc/mixer_paths_tavil.xml

PRODUCT_COPY_FILES += \
    frameworks/av/services/audiopolicy/config/bluetooth_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/bluetooth_audio_policy_configuration.xml \
    frameworks/av/services/audiopolicy/config/default_volume_tables.xml:$(TARGET_COPY_OUT_VENDOR)/etc/default_volume_tables.xml \
    frameworks/av/services/audiopolicy/config/r_submix_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/r_submix_audio_policy_configuration.xml

# Biometrics
PRODUCT_PACKAGES += \
    android.hardware.biometrics.fingerprint@2.1-service

# Camera
PRODUCT_PACKAGES += \
    libgui_shim

# DeviceParts
# Init
PRODUCT_PACKAGES += \
    libinit_sm8150

PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/prebuilt/vendor/etc/fstab.qcom:$(TARGET_COPY_OUT_RECOVERY)/root/first_stage_ramdisk/fstab.qcom

PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/permissions/privapp-permissions-ims.xml:$(TARGET_COPY_OUT_SYSTEM_EXT)/etc/permissions/privapp-permissions-ims.xml

ifeq ($(ZS630KL_BOOT_DIAGNOSTICS):$(TARGET_BUILD_VARIANT),true:userdebug)
PRODUCT_PACKAGES += zs630kl_boot_attempts
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/init/boot-diagnostics.rc:$(TARGET_COPY_OUT_SYSTEM)/etc/init/boot-diagnostics.rc
PRODUCT_SYSTEM_PROPERTIES += log.tag.sscrpcd=S
endif

# Input
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/keylayout/fts_ts.kl:system/usr/keylayout/fts_ts.kl \
    $(LOCAL_PATH)/keylayout/goodixfp.kl:system/usr/keylayout/goodixfp.kl \
    $(LOCAL_PATH)/keylayout/googlekey_input.kl:system/usr/keylayout/googlekey_input.kl

# Prebuilt
PRODUCT_COPY_FILES += \
    $(call find-copy-subdir-files,*,device/asus/I01WD/prebuilt/system,system) \
    $(call find-copy-subdir-files,*,device/asus/I01WD/prebuilt/recovery,recovery/root) \
    $(call find-copy-subdir-files,*,device/asus/I01WD/prebuilt/vendor,vendor)

# Platform feature declarations
PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/handheld_core_hardware.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/handheld_core_hardware.xml \
    frameworks/native/data/etc/android.hardware.telephony.gsm.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.telephony.gsm.xml

# Radio
PRODUCT_PACKAGES += \
    libsqlite.vendor

# Sensors
PRODUCT_PACKAGES += \
    libbinder_shim

# Soong namespaces
PRODUCT_SOONG_NAMESPACES += \
    $(LOCAL_PATH)
