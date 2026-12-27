/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix/export.h"
#include "ctre/phoenix/StatusCodes.h"
#include "ctre/phoenix6/networking/interfaces/DataStructs_Interface.h"

#ifdef __cplusplus
extern "C" {
#endif

    CTREXPORT int c_ctre_phoenix6_get_rets(
        uint16_t spn,
        int networkType,
        return_values_t *ret
    );

#ifdef __cplusplus
}
#endif
