/*
 * Copyright (c) 2026 REV Robotics
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of REV Robotics nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#pragma once

#include <stdint.h>

#include "first/CANA301Driver.h"
#include "rev/REVLibErrors.h"
#include "rev/REVUtils.h"

extern "C" {

typedef struct c_SIM_A301_Obj* c_SIM_A301_handle;
typedef struct c_SIM_A301_FaultManager_Obj* c_SIM_A301_FaultManager_handle;

c_SIM_A301_handle c_SIM_A301_Create(int busId, int deviceId);
void c_SIM_A301_Close(c_SIM_A301_handle handle);
void c_SIM_A301_Destroy(c_SIM_A301_handle handle);
bool c_SIM_A301_IsSim(c_SIM_A301_handle handle);

c_REVLib_ErrorCode c_SIM_A301_SetSetpoint(c_SIM_A301_handle handle,
                                          float setpoint,
                                          float positionVelocity, int ctrl);
float c_SIM_A301_GetSetpoint(c_SIM_A301_handle handle);
bool c_SIM_A301_IsAtSetpoint(c_SIM_A301_handle handle);

c_REVLib_ErrorCode c_SIM_A301_SetVelocity(c_SIM_A301_handle handle,
                                          float velocity);
float c_SIM_A301_GetVelocity(c_SIM_A301_handle handle);

c_REVLib_ErrorCode c_SIM_A301_SetRelativePosition(c_SIM_A301_handle handle,
                                                  float position);
float c_SIM_A301_GetRelativePosition(c_SIM_A301_handle handle);

c_REVLib_ErrorCode c_SIM_A301_SetAbsolutePosition(c_SIM_A301_handle handle,
                                                  float position);
float c_SIM_A301_GetAbsolutePosition(c_SIM_A301_handle handle);

c_SIM_A301_FaultManager_handle c_SIM_A301_GetOrCreateSimFaultManager(
    c_SIM_A301_handle handle);
bool c_SIM_A301_GetSimFaultManagerExists(c_SIM_A301_handle handle);

void c_SIM_A301_SetRawframeFromSimFaults(c_SIM_A301_FaultManager_handle handle,
                                         c_A301_PeriodicStatus1* rawframe);
void c_SIM_A301_ClearSimFaults(c_SIM_A301_FaultManager_handle handle);
}  // extern "C"
