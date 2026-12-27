/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix/export.h"
#include <stdint.h>
#include <string_view>

namespace ctre {
namespace phoenix {
namespace platform {

    CTREXPORT int32_t ReportCANDevice(std::string_view model, uint32_t id, std::string_view canbus);
    CTREXPORT int32_t ReportAPIUsage(std::string_view name, std::string_view data = "");

} //namespace platform
} //namespace phoenix
} //namespace ctre
