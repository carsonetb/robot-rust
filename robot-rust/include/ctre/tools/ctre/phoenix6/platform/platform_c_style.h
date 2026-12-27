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

typedef struct _ctre_canframe_t {
    uint8_t data[64]; //!< Data bytes
    uint8_t len; //!< Number of bytes in payload
    uint64_t hwTimestampUs; //!< Hardware timestamp
    uint64_t swTimestampUs; //!< Software timestamp
} ctre_canframe_t;

typedef enum _ctre_can_state_t {
    CTRE_CAN_STATE_ERROR_ACTIVE = 0,
    CTRE_CAN_STATE_ERROR_WARNING,
    CTRE_CAN_STATE_ERROR_PASSIVE,
    CTRE_CAN_STATE_BUS_OFF,
    CTRE_CAN_STATE_STOPPED,
    CTRE_CAN_STATE_SLEEPING
} ctre_can_state_t;

typedef struct _ctre_canbus_status_t {
    float bus_util; //!< [0, 1]
    uint32_t bus_error;
    uint32_t arbitration_lost;
    uint32_t restarts;
    uint32_t bus_off;
    uint32_t tx_full;
    uint16_t rec;
    uint16_t tec;
    int can_state; //!< ctre_can_state_t
} ctre_canbus_status_t;

typedef enum _ctre_can_speed_t {
    CTRE_CAN_SPEED_CAN2_1Mbps = 0,
    CTRE_CAN_SPEED_CANFD_CTRE = 1,
} ctre_can_speed_t;

CTREXPORT bool c_ctre_phoenix6_platform_canbus_is_network_fd(char const *canbus);
CTREXPORT int32_t c_ctre_phoenix6_platform_canbus_get_status(ctre_canbus_status_t *status, char const *canbus);
CTREXPORT int32_t c_ctre_phoenix6_platform_canbus_sendmessage(uint32_t messageId, uint8_t const *data, uint8_t dataSize, char const *canbus, bool printErr);
CTREXPORT int32_t c_ctre_phoenix6_platform_canbus_receivemessage(uint32_t messageId, ctre_canframe_t *frame, char const *canbus, bool printErr);

CTREXPORT int32_t c_ctre_phoenix6_platform_set_systemcore_can_speed(/*ctre_can_speed_t*/ int speed, char const *canbus);

CTREXPORT int32_t c_ctre_phoenix6_platform_sim_create(int deviceType, char const *canbus, int id);
CTREXPORT int32_t c_ctre_phoenix6_platform_sim_destroy(int deviceType, char const *canbus, int id);
CTREXPORT int32_t c_ctre_phoenix6_platform_sim_destroy_all(void);
CTREXPORT int32_t c_ctre_phoenix6_platform_sim_set_physics_input(int deviceType, char const *canbus, int id, char const *physicsType, double value);
CTREXPORT int32_t c_ctre_phoenix6_platform_sim_get_physics_value(int deviceType, char const *canbus, int id, char const *physicsType, double *value);
CTREXPORT int32_t c_ctre_phoenix6_platform_sim_get_last_error(int deviceType, char const *canbus, int id);

#ifdef __cplusplus
}
#endif
