// Copyright (c) 2025 FRC 6328
// http://github.com/Mechanical-Advantage
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file at
// the root directory of this project.

#pragma once

#include <cstddef>

#ifdef __cplusplus
extern "C" {
#endif

// Starts logging if auto logging is enabled. Called when the REVLib daemon
// starts.
void StatusLoggerDriver_start(void);

// Starts logging regardless of auto logging, and resumes after a stop.
void StatusLoggerDriver_manualStart(void);

void StatusLoggerDriver_stop(void);

bool StatusLoggerDriver_getAutoLogging(void);

// Runs one logger iteration. Called by the REVLib daemon every loop.
void StatusLoggerDriver_read(void);

void StatusLoggerDriver_disableAutoLogging(void);

// Logs the given CAN bus too. Called when a REV device is created on it.
void StatusLoggerDriver_addBus(int busId);

// Sets the log directory and remembers it for later runs. An empty string or
// null returns to the automatic choice (USB drive, then internal storage).
// While logging, the current file is closed and a new one is started in the
// new directory.
void StatusLoggerDriver_setLogDirectory(const char* path);

// Copies the active log directory (or, when not logging, the configured
// directory, empty for automatic) into buffer as a null-terminated string.
// Returns the length of the full string, which may exceed size.
size_t StatusLoggerDriver_getLogDirectory(char* buffer, size_t size);

// Closes the log file and CAN streams. Called when the REVLib daemon stops.
void StatusLoggerDriver_shutdown(void);

// For unit tests only: resets all logger state and overrides the USB root
// (empty to disable USB handling), internal log directory and settings file.
void StatusLoggerDriver_TestOnly_Reset(const char* usbRoot,
                                       const char* internalDirectory,
                                       const char* settingsPath);

#ifdef __cplusplus
}  // extern "C"
#endif
