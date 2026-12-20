// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "mrclib/MrcLibTypes.h"
#include "mrclib/MrcString.h"

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

/**
 * Initializes MrcLib with the given NetworkTables client name.
 *
 * One of the MrcLib initialization functions must be called for MrcLib to
 * communicate with the system server. Other APIs may be called first; they
 * create the local NetworkTables instance and topics without starting a
 * client. Repeated calls with the same name succeed; calls that attempt to
 * change an active client's name return MRC_STATUS_INCOMPATIBLE_STATE.
 *
 * @param clientName non-empty NetworkTables client name
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_Initialize(const struct MRC_String* clientName);

/**
 * Initializes MrcLib for the main robot application.
 *
 * The NetworkTables client is named "MainRobotApp". This function also claims
 * exclusive ownership of the Driver Station control publishers. Other APIs
 * may be called before this function, but only one process may successfully
 * claim ownership at a time.
 *
 * A failed ownership attempt may be retried after the system server becomes
 * available or the existing main robot application exits.
 *
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_InitializeMainRobotApp(void);

/**
 * Eagerly creates all MrcLib NetworkTables subscribers.
 *
 * This function does not start the NetworkTables client or claim ownership of
 * the Driver Station control publishers. It may be called before or after an
 * MrcLib initialization function and may be called repeatedly.
 *
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_InitializeAllSubscribers(void);

/**
 * Sets the directory MrcLib creates its AOS queue files in.
 *
 * The default is /dev/shm/aos. Processes that use the same directory share the
 * Driver Station control channels. Call this before any other MrcLib function;
 * queues that are already open stay where they are.
 *
 * @param directory non-empty directory path
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_SetAosShmBase(const struct MRC_String* directory);

/**
 * Where MrcLib's AOS event loops keep their queues.
 */
MRC_ENUM(MRC_AosEventLoopKind){
    /**
     * Shared memory under the AOS shm base directory, shared with every other
     * process on the machine that uses the same one and outliving all of them.
     * The default, and what a robot needs.
     */
    MRC_AOS_EVENT_LOOP_SHM = 0,
    /**
     * This process's own memory, shared between its threads only and gone when
     * it exits. What simulation and tests use.
     */
    MRC_AOS_EVENT_LOOP_THREAD = 1,
};

/**
 * Sets where the AOS event loops MrcLib builds from here on keep their queues.
 *
 * Loops that already exist keep theirs, and loops of different kinds do not
 * see each other, so call this before any other MrcLib function. Simulation
 * sets MRC_AOS_EVENT_LOOP_THREAD itself in MRC_SimSystemServer_Initialize().
 *
 * @param kind the kind
 * @return status of the operation
 */
MRC_Status MRC_CALLCONV MRC_SetAosEventLoopKind(MRC_AosEventLoopKind kind);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus
