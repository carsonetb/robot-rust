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

    typedef enum _ctre_alert_level_t {
        CTRE_ALERT_LEVEL_HIGH = 0,
        CTRE_ALERT_LEVEL_MEDIUM = 1,
        CTRE_ALERT_LEVEL_LOW = 2,
    } ctre_alert_level_t;

    typedef enum _ctre_alert_level_flags_t {
        CTRE_ALERT_LEVEL_FLAG_HIGH = 1 << CTRE_ALERT_LEVEL_HIGH,
        CTRE_ALERT_LEVEL_FLAG_MEDIUM = 1 << CTRE_ALERT_LEVEL_MEDIUM,
        CTRE_ALERT_LEVEL_FLAG_LOW = 1 << CTRE_ALERT_LEVEL_LOW,
    } ctre_alert_level_flags_t;

    CTREXPORT uint64_t c_ctre_phoenix6_alert_create(char const *group, char const *id, int level, char const *text);
    CTREXPORT void c_ctre_phoenix6_alert_set_debounce(uint64_t handle, double debounceSeconds);
    CTREXPORT void c_ctre_phoenix6_alert_set_active(uint64_t handle, char const *text);
    CTREXPORT void c_ctre_phoenix6_alert_set_inactive(uint64_t handle);

    CTREXPORT uint64_t c_ctre_phoenix6_multi_alert_create(char const *group, char const *id, uint32_t levelFlags, char const *text);
    CTREXPORT void c_ctre_phoenix6_multi_alert_set_debounce(uint64_t handle, double debounceSeconds);
    CTREXPORT void c_ctre_phoenix6_multi_alert_set_active(uint64_t handle, int level, char const *text);
    CTREXPORT void c_ctre_phoenix6_multi_alert_set_inactive(uint64_t handle);

#ifdef __cplusplus
}
#endif
