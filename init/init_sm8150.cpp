/*
   Copyright (c) 2015, The Linux Foundation. All rights reserved.
   Copyright (C) 2020 The OmniRom Project.
   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions are
   met:
    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.
    * Redistributions in binary form must reproduce the above
      copyright notice, this list of conditions and the following
      disclaimer in the documentation and/or other materials provided
      with the distribution.
    * Neither the name of The Linux Foundation nor the names of its
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.
   THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
   WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
   MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
   ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
   BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
   CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
   SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
   BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
   WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
   OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
   IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <android-base/file.h>
#include <android-base/properties.h>
#include <android-base/logging.h>
#include "property_service.h"
#include "vendor_init.h"
#include <sys/resource.h>
#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>

#define CUSTOMER_FILE "mnt/vendor/persist/CUSTOMER"
#define IDCODE_FILE "mnt/vendor/persist/COLOR"
#define VARIANT_FILE "mnt/vendor/persist/COUNTRY"

namespace android {
namespace init {

using android::base::GetProperty;
using android::base::ReadFileToString;
using android::base::SetProperty;

void property_override(const std::string& name, const std::string& value)
{
    size_t valuelen = value.size();

    prop_info* pi = (prop_info*) __system_property_find(name.c_str());
    if (pi != nullptr) {
        __system_property_update(pi, value.c_str(), valuelen);
    }
    else {
        int rc = __system_property_add(name.c_str(), name.size(), value.c_str(), valuelen);
        if (rc < 0) {
            LOG(ERROR) << "property_set(\"" << name << "\", \"" << value << "\") failed: "
                       << "__system_property_add failed";
        }
    }
}

void property_override_dual(char const prop[], char const system_prop[],
    const std::string& value)
{
    property_override(prop, value);
    property_override(system_prop, value);
}

static void set_configs()
{
    std::string variantValue;

    if (ReadFileToString(CUSTOMER_FILE, &variantValue)) {
        property_override("ro.config.CID", variantValue.c_str());
        property_override("ro.vendor.config.CID", variantValue.c_str());
    }
    if (ReadFileToString(IDCODE_FILE, &variantValue)) {
        property_override("ro.config.idcode", variantValue.c_str());
        property_override("ro.vendor.config.idcode", variantValue.c_str());
    }
    if (ReadFileToString(VARIANT_FILE, &variantValue)) {
        property_override("ro.config.versatility", variantValue.c_str());
        property_override("ro.vendor.config.versatility", variantValue.c_str());
    }
}

static void set_fingerprint()
{
    std::string build_asus;
    std::string build_id;
    std::string build_number;
    std::ostringstream fp;
    std::string fingerprint;
    std::string name;
    std::string variant;

    LOG(INFO) << "Starting custom init";

    variant = android::base::GetProperty("ro.config.versatility", "");

    // Set the default "name" string
    if (variant == "EU") {
        property_override("ro.product.vendor.name", "EU_I01WD");
    } else if (variant == "RU") {
        property_override("ro.product.vendor.name", "RU_I01WD");
    }

    name = android::base::GetProperty("ro.product.vendor.name", "");

    LOG(INFO) << name;

    // These should be the only things to change for OTA updates
    build_asus = "18.0610.2106.156";
    build_id = "RKQ1.200710.002";
    build_number = "18.0610.2106.156-0";

    fp << "asus/" << name << "/ASUS_I01WD:11/" << build_id << "/" << build_number << ":user/release-keys";
    fingerprint = fp.str();

    // Set below properties based on variant name
    if (name == "EU_I01WD") {
        property_override("ro.product.carrier", "ASUS-ASUS_I01WD-EU");
    } else if (name == "RU_I01WD") {
        property_override("ro.product.carrier", "ASUS-ZS630KL-RU");
        property_override("ro.product.vendor.model", "ZS630KL");
    } else if (name == "WW_I01WD") {
        property_override("ro.product.carrier", "ASUS-ASUS_I01WD-WW");
    }

    // These properties are the same for all variants
    property_override("ro.build.asus.number", build_number);
    property_override("ro.build.asus.version", build_asus);
    property_override("ro.vendor.asus.build.fp", fingerprint);
}

} //init
} //android

void vendor_load_properties()
{
    android::init::set_configs();
    android::init::set_fingerprint();
}
