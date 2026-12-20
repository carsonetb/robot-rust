// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "mrclib/MrcLibTypes.h"
#include "mrclib/MrcString.h"

#define MRCLIB_MAX_OPMODE_NAME_LENGTH 64
#define MRCLIB_MAX_OPMODE_GROUP_LENGTH 64
#define MRCLIB_MAX_OPMODE_DESCRIPTION_LENGTH 64

/** Use the Driver Station theme for the opmode text or background. */
#define MRC_OPMODE_DEFAULT_COLOR (-1)

MRC_ENUM(MRC_RobotMode){
    MRC_RobotMode_Unknown = 0,
    MRC_RobotMode_Autonomous = 1,
    MRC_RobotMode_Teleoperated = 2,
    MRC_RobotMode_Utility = 3,
};

struct MRC_JoystickOutputs {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint16_t leftRumble;
    uint16_t rightRumble;
    uint16_t leftTriggerRumble;
    uint16_t rightTriggerRumble;
};

struct MRC_OpMode {
    /** Full 64-bit hash from MRC_DsCommsControl_GenerateOpModeHash(). */
    uint64_t hash;
    uint8_t nameLength;
    char name[MRCLIB_MAX_OPMODE_NAME_LENGTH];
    uint8_t groupLength;
    char group[MRCLIB_MAX_OPMODE_GROUP_LENGTH];
    uint8_t descriptionLength;
    char description[MRCLIB_MAX_OPMODE_DESCRIPTION_LENGTH];
    /** MRC_DsCommsControl_GenerateOpModeColor() or MRC_OPMODE_DEFAULT_COLOR. */
    int32_t textColor;
    /** MRC_DsCommsControl_GenerateOpModeColor() or MRC_OPMODE_DEFAULT_COLOR. */
    int32_t backgroundColor;
};

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Writes ANSI encoded text to the Driver Station display.
 *
 * This is part of DsCommsControl so it is scoped to the controlling robot code
 * process initialized with MRC_InitializeMainRobotApp().
 *
 * @param text the ANSI text chunk to write
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV
MRC_DsCommsControl_WriteAnsi(const struct MRC_String* text);

/**
 * Tells the Driver Station communications system whether user code has been
 * started.
 *
 * @param hasUserCode whether user code has been started
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_DsCommsControl_SetHasUserCode(MRC_Bool hasUserCode);

/**
 * Tells the Driver Station communications system whether user code is ready and
 * the robot is ready to receive enable signals.
 *
 * @param hasUserCodeReady whether user code is ready
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV
MRC_DsCommsControl_SetHasUserCodeReady(MRC_Bool hasUserCodeReady);

/**
 * Sets the joystick outputs to be sent to the Driver Station for a given stick
 * index.
 *
 * @param stickIndex the index of the joystick to set outputs for (0-based)
 * @param outputs pointer to the joystick outputs to set
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_DsCommsControl_SetJoystickOutputs(
    int32_t stickIndex, const struct MRC_JoystickOutputs* outputs);

/**
 * Generates a full 64-bit opmode hash from a 56-bit hash and robot mode.
 *
 * The 56-bit hash must be unique per opmode. Hashing the opmode name and
 * keeping the low 56 bits is generally a good way to generate it. Ensure that
 * different opmodes do not have colliding hashes.
 *
 * This function does not require MrcLib initialization.
 *
 * @param hash the opmode hash; only the low 56 bits are used
 * @param robotMode the robot mode associated with the opmode
 * @return the full 64-bit hash with the enabled and reserved bits cleared,
 * suitable for MRC_OpMode::hash
 */
uint64_t MRC_CALLCONV
MRC_DsCommsControl_GenerateOpModeHash(uint64_t hash, MRC_RobotMode robotMode);

/**
 * Packs an RGB color for MRC_OpMode::textColor or MRC_OpMode::backgroundColor.
 * Use MRC_OPMODE_DEFAULT_COLOR for the Driver Station theme. Zero is black.
 *
 * This function does not require MrcLib initialization.
 *
 * @param red red intensity (0-255)
 * @param green green intensity (0-255)
 * @param blue blue intensity (0-255)
 * @return the packed color in 0xRRGGBB format
 */
int32_t MRC_CALLCONV MRC_DsCommsControl_GenerateOpModeColor(uint8_t red,
                                                            uint8_t green,
                                                            uint8_t blue);

/**
 * Sets the opmode trace value.
 *
 * @param trace the trace value to set
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_DsCommsControl_SetOpModeTrace(uint64_t trace);

/**
 * Sets the opmode options for the entire robot. Set the final list before
 * calling MRC_DsCommsControl_SetHasUserCodeReady(true). The Driver Station
 * keeps that list until robot code restarts.
 *
 * @param opModes pointer to an array of opmodes to set
 * @param opModeCount the number of opmodes in the array
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_DsCommsControl_SetOpModeOptions(
    struct MRC_OpMode* opModes, uint16_t opModeCount);

#ifdef __cplusplus
}  // extern "C"
#endif
