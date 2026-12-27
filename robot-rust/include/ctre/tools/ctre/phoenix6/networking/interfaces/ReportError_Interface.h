/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix/export.h"
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

    CTREXPORT void c_ctre_phoenix6_report_error(
        bool isError, int32_t errorCode, char const *details, char const *location,
        void *param, char const* (*getCallStack)(void *param, int skipFrames)
    );

    CTREXPORT void c_ctre_phoenix6_report_status_code(
        int32_t statusCode, char const *location, void *param, char const* (*getCallStack)(void *param, int skipFrames)
    );

#ifdef __cplusplus
}
#endif
