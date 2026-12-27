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
#include <imgui.h>

#include <cstring>
#include <string>

namespace rev::sim {

namespace colors {

/*
 * REV accents. Fixed regardless of theme -- they are the brand and the status
 * vocabulary, and they read acceptably against both light and dark neutrals.
 */

// REV Primary Orange: RGB(240, 90, 40)
constexpr ImVec4 REV_ORANGE =
    ImVec4(240.0f / 255.0f, 90.0f / 255.0f, 40.0f / 255.0f, 1.0f);
constexpr ImVec4 REV_ORANGE_HOVER =
    ImVec4(255.0f / 255.0f, 110.0f / 255.0f, 60.0f / 255.0f, 1.0f);
constexpr ImVec4 REV_ORANGE_ACTIVE =
    ImVec4(200.0f / 255.0f, 70.0f / 255.0f, 25.0f / 255.0f, 1.0f);

// Status colors.
constexpr ImVec4 STATUS_GREEN = ImVec4(0.10f, 0.85f, 0.25f, 1.00f);
constexpr ImVec4 STATUS_RED = ImVec4(0.90f, 0.20f, 0.20f, 1.00f);
constexpr ImVec4 STATUS_WARN = ImVec4(1.00f, 0.80f, 0.00f, 1.00f);

/*
 * Neutrals follow the host. REVLib draws inside WPILib's sim GUI, which the
 * user can put in a light theme; forcing a dark palette left REVLib's windows
 * as black islands in an otherwise light application.
 */
struct Neutrals {
    ImVec4 windowBg;
    ImVec4 childBg;
    ImVec4 popupBg;
    ImVec4 border;
    ImVec4 frameBg;
    ImVec4 frameBgHovered;
    ImVec4 text;
    ImVec4 mutedText;
};

constexpr Neutrals DARK_NEUTRALS = {
    /*windowBg*/ ImVec4(0.05f, 0.05f, 0.05f, 0.95f),
    /*childBg*/ ImVec4(0.12f, 0.12f, 0.12f, 1.00f),
    /*popupBg*/ ImVec4(0.05f, 0.05f, 0.05f, 0.95f),
    /*border*/ ImVec4(0.20f, 0.20f, 0.20f, 1.00f),
    /*frameBg*/ ImVec4(0.12f, 0.12f, 0.12f, 1.00f),
    /*frameBgHovered*/ ImVec4(0.20f, 0.20f, 0.20f, 1.00f),
    /*text*/ ImVec4(1.00f, 1.00f, 1.00f, 1.00f),
    /*mutedText*/ ImVec4(0.65f, 0.65f, 0.65f, 1.00f),
};

constexpr Neutrals LIGHT_NEUTRALS = {
    /*windowBg*/ ImVec4(0.96f, 0.96f, 0.96f, 0.95f),
    /*childBg*/ ImVec4(0.90f, 0.90f, 0.90f, 1.00f),
    /*popupBg*/ ImVec4(0.98f, 0.98f, 0.98f, 0.98f),
    /*border*/ ImVec4(0.72f, 0.72f, 0.72f, 1.00f),
    /*frameBg*/ ImVec4(0.88f, 0.88f, 0.88f, 1.00f),
    /*frameBgHovered*/ ImVec4(0.80f, 0.80f, 0.80f, 1.00f),
    /*text*/ ImVec4(0.05f, 0.05f, 0.05f, 1.00f),
    /*mutedText*/ ImVec4(0.38f, 0.38f, 0.38f, 1.00f),
};

/// True when the surrounding application is running a light theme.
///
/// halsimgui exposes no "what theme are you" query, so this reads the ambient
/// window background's luminance instead. Callers must sample it *before*
/// pushing REVLib's own colors, or they will measure themselves. Nesting is
/// nonetheless safe: an inner guard reads the outer guard's already-themed
/// background and reaches the same answer.
inline bool HostIsLight() {
    const ImVec4& bg = ImGui::GetStyle().Colors[ImGuiCol_WindowBg];
    // Rec. 601 luma, which tracks perceived brightness closely enough to pick
    // a side.
    const float luma = 0.299f * bg.x + 0.587f * bg.y + 0.114f * bg.z;
    return luma > 0.5f;
}

inline const Neutrals& Current() {
    return HostIsLight() ? LIGHT_NEUTRALS : DARK_NEUTRALS;
}

inline ImVec4 WindowBg() { return Current().windowBg; }
inline ImVec4 ChildBg() { return Current().childBg; }
inline ImVec4 PopupBg() { return Current().popupBg; }
inline ImVec4 Border() { return Current().border; }
inline ImVec4 FrameBg() { return Current().frameBg; }
inline ImVec4 FrameBgHovered() { return Current().frameBgHovered; }
inline ImVec4 Text() { return Current().text; }
inline ImVec4 MutedText() { return Current().mutedText; }

}  // namespace colors

/// RAII guard: pushes the REV style on construction and pops it on destruction.
struct ScopedREVStyle {
    ScopedREVStyle() {
        // Sampled first, before anything is pushed -- see colors::HostIsLight.
        const colors::Neutrals& n = colors::Current();

        ImGui::PushStyleColor(ImGuiCol_Text, n.text);
        ImGui::PushStyleColor(ImGuiCol_TextDisabled, n.mutedText);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, n.windowBg);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, n.childBg);
        ImGui::PushStyleColor(ImGuiCol_PopupBg, n.popupBg);
        ImGui::PushStyleColor(ImGuiCol_Border, n.border);

        ImGui::PushStyleColor(ImGuiCol_TitleBg, n.windowBg);
        ImGui::PushStyleColor(ImGuiCol_TitleBgActive, colors::REV_ORANGE);
        ImGui::PushStyleColor(ImGuiCol_Header,
                              ImVec4(colors::REV_ORANGE.x, colors::REV_ORANGE.y,
                                     colors::REV_ORANGE.z, 0.35f));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, colors::REV_ORANGE_HOVER);
        ImGui::PushStyleColor(ImGuiCol_HeaderActive, colors::REV_ORANGE_ACTIVE);

        ImGui::PushStyleColor(ImGuiCol_Button, colors::REV_ORANGE);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, colors::REV_ORANGE_HOVER);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, colors::REV_ORANGE_ACTIVE);

        ImGui::PushStyleColor(ImGuiCol_FrameBg, n.frameBg);
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, n.frameBgHovered);
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive,
                              ImVec4(colors::REV_ORANGE.x, colors::REV_ORANGE.y,
                                     colors::REV_ORANGE.z, 0.40f));

        ImGui::PushStyleColor(ImGuiCol_SliderGrab, colors::REV_ORANGE);
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive,
                              colors::REV_ORANGE_HOVER);
        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, colors::REV_ORANGE);

        ImGui::PushStyleColor(ImGuiCol_Tab, n.childBg);
        ImGui::PushStyleColor(ImGuiCol_TabHovered, colors::REV_ORANGE_HOVER);
        ImGui::PushStyleColor(ImGuiCol_TabActive, colors::REV_ORANGE);

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 6.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, 4.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, 4.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 4.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
        // ImGui's default (4, 3) leaves button text nearly touching the edges.
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f, 5.0f));
    }

    ~ScopedREVStyle() {
        ImGui::PopStyleVar(kStyleVarCount);
        ImGui::PopStyleColor(kStyleColorCount);
    }

    ScopedREVStyle(const ScopedREVStyle&) = delete;
    ScopedREVStyle& operator=(const ScopedREVStyle&) = delete;

private:
    // Keep these in step with the pushes above. Popping the wrong count
    // corrupts ImGui's stacks for every window drawn afterwards, including
    // WPILib's own, and the symptom appears far from the cause.
    static constexpr int kStyleColorCount = 23;
    static constexpr int kStyleVarCount = 7;
};

class REVStyle {
public:
    static void SectionHeader(const char* label) {
        ImGui::Spacing();
        ImGui::TextColored(colors::REV_ORANGE, "%s", label);
        ImGui::Separator();
        ImGui::Spacing();
    }

    static void StatusIndicator(const char* label, bool active) {
        ImVec4 color = active ? colors::STATUS_GREEN : colors::STATUS_RED;
        ImGui::TextColored(color, "[%s] ", active ? "ON" : "OFF");
        ImGui::SameLine();
        ImGui::Text("%s", label);
    }

    /// Draws `text` wrapped to `width` (the space left on the current line
    /// when zero), breaking only at spaces and newlines.
    ///
    /// ImGui's own wrapping also breaks after '.', ',' and the like, which
    /// splits "SparkSim.setBusFidelity()" or "12.5" across two lines. A word
    /// longer than the width is drawn whole rather than broken.
    static void TextWrappedAtSpaces(const char* text, float width = 0.0f) {
        if (width <= 0.0f) {
            width = ImGui::GetContentRegionAvail().x;
        }
        // A window squeezed to almost nothing still gets a few words a line,
        // rather than one per line.
        width = width < ImGui::GetFontSize() * 6.0f
                    ? ImGui::GetFontSize() * 6.0f
                    : width;
        const char* const end = text + std::strlen(text);
        const char* para = text;
        while (para <= end) {
            const char* paraEnd = static_cast<const char*>(
                std::memchr(para, '\n', static_cast<size_t>(end - para)));
            if (paraEnd == nullptr) paraEnd = end;
            if (para == paraEnd) {
                // A blank line, kept so paragraphs stay apart.
                ImGui::TextUnformatted("");
            }
            const char* line = para;
            while (line < paraEnd) {
                // Grow the line a word at a time while it fits; the first word
                // goes on whatever its width.
                const char* lineEnd = nullptr;
                const char* scan = line;
                while (true) {
                    const char* space = static_cast<const char*>(std::memchr(
                        scan, ' ', static_cast<size_t>(paraEnd - scan)));
                    const char* wordEnd = space == nullptr ? paraEnd : space;
                    if (lineEnd != nullptr &&
                        ImGui::CalcTextSize(line, wordEnd).x > width) {
                        break;
                    }
                    lineEnd = wordEnd;
                    if (wordEnd == paraEnd) break;
                    scan = wordEnd + 1;
                }
                ImGui::TextUnformatted(line, lineEnd);
                line = lineEnd;
                while (line < paraEnd && *line == ' ') line++;
            }
            if (paraEnd == end) break;
            para = paraEnd + 1;
        }
    }

    /// As TextWrappedAtSpaces, in a colour of the caller's choosing.
    static void WrappedColored(const ImVec4& color, const char* text) {
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        TextWrappedAtSpaces(text);
        ImGui::PopStyleColor();
    }

    /// Explanatory text, muted and wrapped to the window.
    ///
    /// Takes a plain string rather than a format: these are all literals, and a
    /// runtime format string here would trip -Werror=format-nonliteral on the
    /// Linux cross-compiles.
    static void WrappedMuted(const char* text) {
        WrappedColored(colors::MutedText(), text);
    }

    /// A tooltip that wraps rather than stretching into one long line. ImGui
    /// gives tooltips no width limit at all.
    static void WrappedTooltip(const char* text) {
        ImGui::BeginTooltip();
        TextWrappedAtSpaces(text, ImGui::GetFontSize() * 32.0f);
        ImGui::EndTooltip();
    }
};

}  // namespace rev::sim
#endif
