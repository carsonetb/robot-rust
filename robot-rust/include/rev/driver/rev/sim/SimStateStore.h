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

#if defined(_WIN32) || defined(__APPLE__) || \
    (defined(__linux__) && !defined(__FRC_ROBORIO__))

#include <string>

namespace rev::sim {

/// Reads and writes REVLib's simulator state to a file of its own.
///
/// This used to ride halsimgui's `imgui.ini` through a custom
/// ImGuiSettingsHandler. That never worked reliably: ImGui reads the .ini once,
/// during the first NewFrame after the context is created, and dispatches only
/// to handlers registered before that read -- while REVLib registers from
/// halsimgui's extension announcement, which happens later. The save side is no
/// better, since whether WriteAllFn ever runs depends on halsimgui's own ini
/// handling and on IniFilename being set at all.
///
/// Owning a file removes the dependency on somebody else's load order
/// entirely, and a JSON file beside the .ini is what comparable simulator
/// extensions do.
class SimStateStore {
public:
    /// Default file name, created in the process's working directory -- the
    /// same place halsimgui puts imgui.ini, so a project's simulator state
    /// travels with the project rather than with the user account.
    static constexpr const char* kFileName = "revlibsim.json";

    static SimStateStore& GetInstance();

    /// Reads the file and applies it. Safe to call when the file is absent,
    /// which is simply a first run.
    void Load();

    /// Where the file is: revlibsim.json in the working directory, unless a
    /// test moved it.
    std::string FilePath() const { return Path(); }

    /// Writes the current state if it differs from what was last written.
    ///
    /// Called every simulator cycle, so it compares before touching the disk:
    /// a GUI that rewrites a file fifty times a second for no reason is a
    /// nuisance to anyone watching the directory, and on some setups a
    /// synchronising one.
    void SaveIfChanged();

    /// Forces the next SaveIfChanged to write. Called by SetPathForTest, which
    /// is the only way a test switches files.
    void ResetForTest();

    /// Overrides the path, so a test does not litter the working directory or
    /// depend on what is already there.
    void SetPathForTest(std::string path);

    SimStateStore(const SimStateStore&) = delete;
    SimStateStore& operator=(const SimStateStore&) = delete;

private:
    SimStateStore() = default;

    std::string Path() const;

    std::string m_pathOverride;
    std::string m_lastWritten;
    bool m_everWritten = false;
};

}  // namespace rev::sim

extern "C" {
void c_SIM_StateStore_Load(void);
void c_SIM_StateStore_SaveIfChanged(void);
void c_SIM_StateStore_SetPathForTest(const char* path);
}  // extern "C"

#endif
