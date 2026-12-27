/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix/export.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

CTREXPORT double c_ctre_phoenix6_get_current_time_seconds(void);
CTREXPORT double c_ctre_phoenix6_get_monotonic_time_seconds(void);
CTREXPORT bool c_ctre_phoenix6_is_simulation(void);
CTREXPORT bool c_ctre_phoenix6_is_replay(void);

#ifdef __cplusplus
}
#endif
