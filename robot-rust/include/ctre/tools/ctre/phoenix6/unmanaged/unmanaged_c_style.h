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

CTREXPORT void c_ctre_phoenix6_unmanaged_feed_enable(int timeoutMs);
CTREXPORT bool c_ctre_phoenix6_unmanaged_get_enable_state(void);
CTREXPORT void c_ctre_phoenix6_unmanaged_set_transmit_enable(bool enable);
CTREXPORT bool c_ctre_phoenix6_unmanaged_get_transmit_enable(void);
CTREXPORT int c_ctre_phoenix6_unmanaged_get_phoenix_version(void);
CTREXPORT int c_ctre_phoenix6_unmanaged_get_api_compliancy(void);
CTREXPORT void c_ctre_phoenix6_unmanaged_load_phoenix(void);

#ifdef __cplusplus
}
#endif
