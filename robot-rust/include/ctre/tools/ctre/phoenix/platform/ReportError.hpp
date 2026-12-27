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

    CTREXPORT void ReportError(
        bool isError, int32_t errorCode, std::string_view details,
        std::string_view location, std::string_view stackTrace
    );

} // namespace platform
} // namespace phoenix
} // namespace ctre
