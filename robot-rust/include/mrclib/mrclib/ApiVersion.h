// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "mrclib/MrcLibTypes.h"

/** Oldest caller API version supported by this MrcLib. */
#define MRC_MIN_API_VERSION 13

/** API version provided by this MrcLib and requested by these headers. */
#define MRC_API_VERSION 17

#ifdef __cplusplus
extern "C" {
#endif
/**
 * Checks whether a caller API version is supported by this MrcLib.
 *
 * @param version caller API version
 * @return MRC_STATUS_SUCCESS if supported,
 * MRC_STATUS_API_VERSION_TOO_OLD if below MRC_MIN_API_VERSION, or
 * MRC_STATUS_API_VERSION_TOO_NEW if above MRC_API_VERSION
 */
MRC_Status MRC_CheckApiVersion(uint32_t version);
#ifdef __cplusplus
}  // extern "C"
#endif

#define MRC_CHECK_API_VERSION() MRC_CheckApiVersion(MRC_API_VERSION)
