/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix/StatusCodes.h"
#include "ctre/phoenix/export.h"
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

	CTREXPORT int c_ctre_phoenix6_orchestra_Create(uint16_t *id);
	CTREXPORT int c_ctre_phoenix6_orchestra_Close(uint16_t id);
	CTREXPORT int c_ctre_phoenix6_orchestra_AddDevice(uint16_t id, char const *network, uint32_t deviceHash);
	CTREXPORT int c_ctre_phoenix6_orchestra_AddDeviceWithTrack(uint16_t id, char const *network, uint32_t deviceHash, uint16_t trackNum);
	CTREXPORT int c_ctre_phoenix6_orchestra_ClearDevices(uint16_t id);
	CTREXPORT int c_ctre_phoenix6_orchestra_LoadMusic(uint16_t id, char const *filepath);
	CTREXPORT int c_ctre_phoenix6_orchestra_Play(uint16_t id);
	CTREXPORT int c_ctre_phoenix6_orchestra_Pause(uint16_t id);
	CTREXPORT int c_ctre_phoenix6_orchestra_Stop(uint16_t id);
	CTREXPORT int c_ctre_phoenix6_orchestra_IsPlaying(uint16_t id, bool *bIsPlaying);
	CTREXPORT int c_ctre_phoenix6_orchestra_GetCurrentTime(uint16_t id, double *timeSeconds);

#ifdef __cplusplus
}
#endif
