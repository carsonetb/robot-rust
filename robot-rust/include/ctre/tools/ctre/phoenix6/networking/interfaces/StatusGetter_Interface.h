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
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

    CTREXPORT int c_ctre_phoenix6_get_signal(
        size_t num_signals,
        signal_values_t const *signal_list,
        return_values_t *return_list,
        bool bWaitForUpdate,
        double timeoutSeconds);

#ifdef __cplusplus
}
#endif
