/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include <stdint.h>
#include "ctre/phoenix/export.h"

#ifdef __cplusplus
extern "C" {
#endif

    /** Creates the Phoenix Diagnostic Server on the default port */
    CTREXPORT void c_ctre_phoenix_diagnostics_Create();
    /** Creates the Phoenix Diagnostic Server on the given port */
    CTREXPORT void c_ctre_phoenix_diagnostics_CreateOnPort(int port);
    /**
     * \brief Sets the duration of the delay before starting the Phoenix diagnostics server.
     *
     * \param secondsToStart The delay (in seconds) before starting the server. A value of
     *                       0 will start the server immediately. A negative value will signal
     *                       the server to shutdown or never start.
     */
    CTREXPORT void c_ctre_phoenix_diagnostics_SetSecondsToStart(double secondsToStart);
    /** Allows the program to terminate early from a remote shutdown command (disabled by default) */
    CTREXPORT void c_ctre_phoenix_diagnostics_EnableEarlyShutdown();
    /** Safely disposes of the Phoenix Diagnostic Server */
    CTREXPORT void c_ctre_phoenix_diagnostics_Dispose();

#ifdef __cplusplus
}
#endif
