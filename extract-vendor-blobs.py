#!/usr/bin/env -S PYTHONPATH=../../../tools/extract-utils python3
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#
# Extracts the vendor-partition blobs listed in proprietary-files-vendor.txt
# into vendor/asus/I01WD-blobs. Use ASUS WW-18.0610.2106.156 vendor
# unpacked by the port's extract-stock.py:
#   ./extract-vendor-blobs.py /path/to/root   (containing vendor/)
#

import os

from extract_utils.fixups_blob import (
    blob_fixup,
    blob_fixups_user_type,
)
from extract_utils.fixups_lib import (
    lib_fixups,
    lib_fixups_user_type,
)
from extract_utils.main import (
    ExtractUtils,
    ExtractUtilsModule,
)

blob_fixups: blob_fixups_user_type = {
    'vendor/etc/init/android.hardware.gatekeeper@1.0-service-qti.rc': blob_fixup()
        .regex_replace(r'(?m)^    class early_hal$',
                       '    interface android.hardware.gatekeeper@1.0::IGatekeeper default\n    class early_hal'),
    'vendor/etc/init/android.hardware.keymaster@4.0-service-qti.rc': blob_fixup()
        .regex_replace(r'(?m)^    class early_hal$',
                       '    interface android.hardware.keymaster@4.0::IKeymasterDevice default\n    class early_hal'),
    'vendor/etc/init/netmgrd.rc': blob_fixup()
        .regex_replace(r'(?m)^    #Load rmnet_core driver\n', '')
        .regex_replace(r'(?m)^    exec [^\n]*/5\.4-gki[^\n]*\n', '')
        .regex_replace(r'(?m)^    exec [^\n]*\brmnet_(?:ctl|core)\b[^\n]*\n', '')
        .regex_replace(r'(?m)^on property:persist\.vendor\.data\.offload_ko_load=[01]\n(?:    [^\n]*\n)*', ''),
    'vendor/lib64/libgf_hal.so': blob_fixup()
        .fix_soname(),
    'vendor/lib64/libvendor.goodix.hardware.biometrics.fingerprint@2.1.so': blob_fixup()
        .add_needed('libhidlbase_shim.so'),
    'vendor/lib/libxditk_arch.so': blob_fixup()
        .add_needed('libasus_camera_compat.so'),
    'vendor/lib/libvidhance.so': blob_fixup()
        .clear_symbol_version('__aeabi_d2lz')
        .clear_symbol_version('__aeabi_f2lz')
        .clear_symbol_version('__aeabi_idiv')
        .clear_symbol_version('__aeabi_idivmod')
        .clear_symbol_version('__aeabi_l2d')
        .add_needed('libcompiler_rt.so')
        .add_needed('libasus_camera_compat.so'),
    'vendor/lib64/libvidhance.so': blob_fixup()
        .add_needed('libcompiler_rt.so')
        .add_needed('libasus_camera_compat.so'),
    'vendor/etc/init/android.hardware.drm@1.3-service.widevine.rc': blob_fixup()
        .regex_replace(r'writepid.*', 'task_profiles ProcessCapacityHigh HighPerformance'),
    'vendor/etc/init/android.hardware.neuralnetworks@1.3-service-qti.rc': blob_fixup()
        .regex_replace(r'writepid.*', 'task_profiles NNApiHALPerformance'),
    'vendor/etc/init/android.hardware.sensors@2.0-service-multihal.rc': blob_fixup()
        .regex_replace(r'writepid.*', 'task_profiles ServiceCapacityLow'),
    'vendor/etc/init/vendor.qti.media.c2@1.0-service.rc': blob_fixup()
        .regex_replace(r'writepid.*', 'task_profiles ProcessCapacityHigh HighPerformance'),
    (
        'vendor/lib/mediadrm/libwvdrmengine.so',
        'vendor/lib64/mediadrm/libwvdrmengine.so',
        'vendor/lib64/libwvhidl.so',
    ): blob_fixup()
        .add_needed('libcrypto_shim.so'),
}  # fmt: skip

namespace_imports = [
    'device/asus/I01WD',
    'device/asus/sm8150-common',
    'hardware/qcom-caf/sm8150',
    'hardware/qcom-caf/wlan/qcwcn',
    'hardware/qcom-caf/wlan',
    'vendor/qcom/opensource/commonsys-intf/display',
    'vendor/qcom/opensource/data-ipa-cfg-mgr-legacy-um',
    'vendor/qcom/opensource/dataservices',
    'vendor/qcom/opensource/commonsys/display',
    'vendor/qcom/opensource/display',
]

module = ExtractUtilsModule(
    'I01WD-blobs',
    'asus',
    device_rel_path='device/asus/I01WD',
    blob_fixups=blob_fixups,
    lib_fixups=lib_fixups,
    namespace_imports=namespace_imports,
    skip_main_proprietary_file=True,
)

module.add_proprietary_file('proprietary-files-vendor.txt')

if __name__ == '__main__':
    # Generate in a fresh directory without changing the makefile namespace.
    if stage := os.environ.get('I01WD_VENDOR_STAGE'):
        os.mkdir(stage)
        module.vendor_path = stage
    utils = ExtractUtils.device(module)
    utils.run()
