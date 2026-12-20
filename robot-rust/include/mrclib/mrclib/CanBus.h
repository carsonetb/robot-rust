// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "mrclib/MrcLibTypes.h"
#include "mrclib/MrcString.h"

#define MRC_CAN_BUS_DEFAULT_TIMEOUT_MS 5000
#define MRC_CAN_BUS_OWNER_MAX_LENGTH 12

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

MRC_ENUM(MRC_CanBusMode){
    MRC_CAN_BUS_MODE_UNKNOWN = 0,
    MRC_CAN_BUS_MODE_CLASSIC = 1,
    MRC_CAN_BUS_MODE_FD_5M = 2,
    MRC_CAN_BUS_MODE_OTHER = 3,
};

struct MRC_CanBusState {
    MRC_CanBusMode mode;
    uint32_t bitrate;
    uint32_t dataBitrate;
    MRC_Bool fd;
    MRC_Bool up;
    MRC_Bool owned;
};

/**
 * Puts a CAN bus on the given mode and waits for the result.
 *
 * A change takes one to two seconds, during which the bus is down. A bus
 * that has an owner cannot be changed.
 *
 * @param bus CAN bus number in the range 0-4
 * @param mode MRC_CAN_BUS_MODE_CLASSIC or MRC_CAN_BUS_MODE_FD_5M
 * @param timeoutMs longest time to wait in milliseconds
 * @return MRC_STATUS_SUCCESS if the bus is up on the mode,
 *         MRC_STATUS_REQUEST_REFUSED if the request was refused,
 *         MRC_STATUS_TIMEOUT if there was no result in time, or
 *         MRC_STATUS_INCOMPATIBLE_STATE if the CAN configuration service
 *         was not available in time
 */
MRC_Status MRC_CALLCONV MRC_CanBus_SetMode(uint8_t bus, MRC_CanBusMode mode,
                                           uint32_t timeoutMs);

/**
 * Gets the mode a CAN bus is on.
 *
 * If nothing has been reported yet, stores MRC_CAN_BUS_MODE_UNKNOWN and
 * returns MRC_STATUS_NO_VALUE.
 *
 * @param bus CAN bus number in the range 0-4
 * @param mode pointer to store the mode
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_CanBus_GetMode(uint8_t bus, MRC_CanBusMode* mode);

/**
 * Gets the state of a CAN bus.
 *
 * If nothing has been reported yet, stores a zeroed state and returns
 * MRC_STATUS_NO_VALUE.
 *
 * @param bus CAN bus number in the range 0-4
 * @param state pointer to store the state
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_CanBus_GetState(uint8_t bus,
                                            struct MRC_CanBusState* state);

/**
 * Checks that a CAN bus is up on the given mode.
 *
 * @param bus CAN bus number in the range 0-4
 * @param mode MRC_CAN_BUS_MODE_CLASSIC or MRC_CAN_BUS_MODE_FD_5M
 * @return MRC_STATUS_SUCCESS if the bus is up on the mode,
 *         MRC_STATUS_INCOMPATIBLE_STATE if it is not, or
 *         MRC_STATUS_NO_VALUE if nothing has been reported yet
 */
MRC_Status MRC_CALLCONV MRC_CanBus_CheckMode(uint8_t bus, MRC_CanBusMode mode);

/**
 * Gets why the last mode request for a CAN bus was not applied.
 *
 * The text is empty if the request was applied. Free the string with
 * MRC_FreeString().
 *
 * @param bus CAN bus number in the range 0-4
 * @param error pointer to store the error text
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_CanBus_GetLastError(uint8_t bus,
                                                struct MRC_String* error);

/**
 * Sets the owner of a CAN bus and waits for the result.
 *
 * A bus without an owner takes the name. A bus with a different owner keeps
 * it. While a bus has an owner every mode request for it is refused.
 * Clearing clears the owner whichever component set it.
 *
 * @param bus CAN bus number in the range 0-4
 * @param owner name of 1 to MRC_CAN_BUS_OWNER_MAX_LENGTH printable ASCII
 *              characters, or NULL or empty to clear the owner
 * @param timeoutMs longest time to wait in milliseconds
 * @return MRC_STATUS_SUCCESS if the name was taken or the owner cleared,
 *         MRC_STATUS_REQUEST_REFUSED if the name was refused,
 *         MRC_STATUS_TIMEOUT if there was no result in time, or
 *         MRC_STATUS_INCOMPATIBLE_STATE if the CAN configuration service
 *         was not available in time
 */
MRC_Status MRC_CALLCONV MRC_CanBus_SetOwner(uint8_t bus,
                                            const struct MRC_String* owner,
                                            uint32_t timeoutMs);

/**
 * Gets why the last MRC_CanBus_SetOwner call of this process for a CAN bus
 * was refused.
 *
 * The text is empty if the call was not refused. Free the string with
 * MRC_FreeString().
 *
 * @param bus CAN bus number in the range 0-4
 * @param error pointer to store the error text
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_CanBus_GetOwnerError(uint8_t bus,
                                                 struct MRC_String* error);

/**
 * Gets the owner of a CAN bus.
 *
 * The text is empty if the bus has no owner. Free the string with
 * MRC_FreeString().
 *
 * @param bus CAN bus number in the range 0-4
 * @param owner pointer to store the owner name
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_CanBus_GetOwner(uint8_t bus,
                                            struct MRC_String* owner);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus
