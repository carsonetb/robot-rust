/*
 * Copyright (c) 2025-2026 REV Robotics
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

#include <string>
#include <string_view>

/**
 * Logs CAN traffic from REV devices to a REV binary log (.revlog), which
 * AdvantageScope can open.
 *
 * <p>Logging starts automatically when the first REV device (SPARK, Servo
 * Hub, detached encoder or A301) is created on a real robot. Every REV status
 * frame is recorded from <code>CAN_S0</code> and from each CAN bus a REV device
 * is created on, including frames from devices your code never creates. The
 * Driver Station state (enabled, mode) and match information are recorded too,
 * so AdvantageScope can line the log up with other logs.
 *
 * <p><b>Where logs go:</b> on SystemCore, the <code>logs</code> folder of a
 * USB drive if one is attached when logging starts, otherwise
 * <code>/home/systemcore/logs</code>. These are the same folders WPILib's
 * DataLogManager uses. Use SetLogDirectory() to choose another folder.
 *
 * <p><b>File names:</b> a log starts as
 * <code>REV_TBD_&lt;random&gt;.revlog</code>. Once the Driver Station has
 * been connected for a second and the system clock is set, it is renamed to
 * <code>REV_&lt;yyyyMMdd&gt;_&lt;HHmmss&gt;.revlog</code> (UTC). When the FMS
 * provides match information, it is renamed again to include the event and
 * match, for example <code>REV_20261010_183205_CASJ_Q12.revlog</code>.
 * <code>REV_TBD_</code> files left by runs that never connected to a Driver
 * Station are deleted the next time logging starts, so copy them off first if
 * you need them.
 *
 * <p><b>USB drives:</b> a drive connected while logging is reported with a
 * warning and is used from the next start. If the drive being logged to is
 * removed, an error is reported and logging continues in a new file in
 * <code>/home/systemcore/logs</code>.
 *
 * <p><b>Simulation:</b> StatusLogger logs the simulated CAN bus, into
 * <code>logs</code> in the directory the simulation runs from, but only once
 * Start() is called: it never starts on its own in simulation.
 */
class StatusLogger final {
public:
    StatusLogger() = delete;

    /**
     * Starts logging, or resumes logging after Stop().
     *
     * <p>In most cases this is not required, because logging starts
     * automatically when the first REV device is created. Use it after
     * DisableAutoLogging(), or to resume after Stop(). If no REV device has
     * been created yet, the log file is opened now with the start time, and
     * frames are recorded once the first device is created.
     *
     * @see Stop()
     * @see DisableAutoLogging()
     */
    static void Start();

    /**
     * Pauses logging.
     *
     * <p>While stopped, no data is written to the log. The log file stays
     * open, and logging can be resumed at any time with Start().
     *
     * @see Start()
     * @see DisableAutoLogging()
     */
    static void Stop();

    /**
     * Prevents logging from starting automatically.
     *
     * <p><b>IMPORTANT:</b> Call this before any REV device is created, ideally
     * as the first line of your robot's constructor. If automatic logging has
     * already opened a log file, that file is closed, and deleted if nothing
     * was written to it.
     *
     * <p>After calling this, nothing is logged until Start() is called.
     *
     * @see Start()
     * @see Stop()
     */
    static void DisableAutoLogging();

    /**
     * Sets the folder logs are written to, and remembers it for later runs.
     *
     * <p>The folder is created if needed. If it can't be written to, a warning
     * is reported and logs go to the automatic location instead (a USB drive
     * if attached, otherwise <code>/home/systemcore/logs</code>).
     *
     * <p>If logging has already started, the current log file is closed and
     * logging continues in a new file in the new folder. The folder is saved
     * on the robot, so later runs log there from the start without calling
     * this again. If the saved folder is unavailable at startup (for example,
     * a USB drive that isn't attached), that run uses the automatic location
     * and the setting is kept.
     *
     * @param path The folder to log to, or an empty string to clear the saved
     *     folder and return to the automatic location
     * @see GetLogDirectory()
     */
    static void SetLogDirectory(std::string_view path);

    /**
     * Gets the folder logs are being written to.
     *
     * @return The folder of the current log file while logging. Otherwise,
     *     the folder set with SetLogDirectory(), or an empty string for the
     *     automatic location.
     * @see SetLogDirectory()
     */
    static std::string GetLogDirectory();
};
