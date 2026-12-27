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

// Pure helpers for the StatusLogger. Nothing here touches the HAL, the
// backend driver or the filesystem, so all of it can be unit tested directly.
// See docs/revlog-format-v2.md for the file format.

#pragma once

#include <stdint.h>

#include <algorithm>
#include <cctype>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <format>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace rev::statuslogger {

// ---------------------------------------------------------------------------
// CAN IDs
// ---------------------------------------------------------------------------

inline constexpr uint32_t kManufacturerREV = 5;
// FIRST, the A301's manufacturer
inline constexpr uint32_t kManufacturerFIRST = 3;
inline constexpr uint32_t kDeviceIdMask = 0x3f;
// Matches every device number of one API (class and index)
inline constexpr uint32_t kSingleApiMask = 0x1fffffc0;
// Matches every API index and device number of one API class
inline constexpr uint32_t kApiClassMask = 0x1ffffc00;
// Matches one manufacturer's API class for every device type, API index and
// device number
inline constexpr uint32_t kManufacturerApiClassMask = 0x00fffc00;
inline constexpr uint32_t kPeriodicApiClass = 46;

constexpr uint32_t MakeCanId(uint32_t deviceType, uint32_t manufacturer,
                             uint32_t apiClass, uint32_t apiIndex,
                             uint32_t deviceId = 0) {
    return ((deviceType & 0x1f) << 24) | ((manufacturer & 0xff) << 16) |
           ((apiClass & 0x3f) << 10) | ((apiIndex & 0xf) << 6) |
           (deviceId & kDeviceIdMask);
}

// A device family the logger asks for firmware versions
struct DeviceSpec {
    const char* name;
    // Frame the logger sends to ask for the firmware version
    uint32_t firmwareRequestId;
    // True to send the request as an RTR frame, false for a data frame
    bool firmwareRequestIsRtr;
    // Data length of the request (the DLC, for an RTR frame)
    uint8_t firmwareRequestLength;
    // Frame the device answers with; matched with kSingleApiMask. Its
    // manufacturer and device type also identify the family's status frames.
    uint32_t firmwareResponseId;
};

// True if both IDs have the same manufacturer and device type
constexpr bool SameDeviceFamily(uint32_t a, uint32_t b) {
    return (a & 0x1fff0000) == (b & 0x1fff0000);
}

// ---------------------------------------------------------------------------
// Robot state (HAL control word bit layout)
// ---------------------------------------------------------------------------

inline constexpr int64_t kControlWordFmsAttached = int64_t{1} << 60;
inline constexpr int64_t kControlWordDsAttached = int64_t{1} << 61;

// ---------------------------------------------------------------------------
// Records (format v2, see docs/revlog-format-v2.md)
// ---------------------------------------------------------------------------

inline constexpr uint8_t kFormatMajorVersion = 2;
inline constexpr uint8_t kFormatMinorVersion = 0;

inline constexpr uint8_t kRecordHeader = 3;
inline constexpr uint8_t kRecordBusTable = 4;
inline constexpr uint8_t kRecordFirmware = 5;
inline constexpr uint8_t kRecordFrames = 6;
inline constexpr uint8_t kRecordRobotState = 7;
inline constexpr uint8_t kRecordMatchInfo = 8;
inline constexpr uint8_t kRecordLoggerEvent = 9;
inline constexpr uint8_t kRecordDiagnostics = 10;

inline constexpr size_t kMaxFrameData = 64;
inline constexpr uint64_t kMaxFrameOffsetUs = 0xffff;

enum class LoggerEvent : uint8_t {
    kStarted = 1,
    kCapturing = 2,
    kStopped = 3,
    kResumed = 4,
    kUsbRemoved = 5,
    kDirectoryChanged = 6,
};

enum class DiagnosticKind : uint8_t {
    kStreamOverflow = 1,
};

constexpr uint8_t RequiredBytes(uint32_t value) {
    if (value <= 0xff) return 1;
    if (value <= 0xffff) return 2;
    if (value <= 0xffffff) return 3;
    return 4;
}

inline void AppendLittleEndian(std::vector<uint8_t>& out, uint64_t value,
                               uint8_t bytes) {
    for (uint8_t i = 0; i < bytes; i++) {
        out.push_back(static_cast<uint8_t>(value >> (8 * i)));
    }
}

// A string with a one-byte length prefix, cut to 255 bytes
inline void AppendShortString(std::vector<uint8_t>& out,
                              std::string_view text) {
    const size_t n = std::min<size_t>(text.size(), 255);
    out.push_back(static_cast<uint8_t>(n));
    out.insert(out.end(), text.begin(), text.begin() + n);
}

// Appends one framed record. Empty payloads are not written.
inline void AppendRecord(std::vector<uint8_t>& out, uint8_t recordId,
                         const uint8_t* payload, size_t size) {
    if (size == 0) return;
    const uint32_t size32 = static_cast<uint32_t>(size);
    const uint8_t sizeBytes = RequiredBytes(size32);
    // Bits 0-1: id width - 1 (always 0), bits 2-3: size width - 1
    out.push_back(static_cast<uint8_t>(((sizeBytes - 1) & 0x3) << 2));
    out.push_back(recordId);
    AppendLittleEndian(out, size32, sizeBytes);
    out.insert(out.end(), payload, payload + size);
}

inline void AppendRecord(std::vector<uint8_t>& out, uint8_t recordId,
                         const std::vector<uint8_t>& payload) {
    AppendRecord(out, recordId, payload.data(), payload.size());
}

inline void AppendHeaderRecord(std::vector<uint8_t>& out, uint64_t startUs,
                               uint64_t wallClockUs, std::string_view writer) {
    std::vector<uint8_t> payload{
        'R', 'E', 'V', 'L', 'O', 'G', kFormatMajorVersion, kFormatMinorVersion};
    AppendLittleEndian(payload, startUs, 8);
    AppendLittleEndian(payload, wallClockUs, 8);
    AppendShortString(payload, writer);
    AppendRecord(out, kRecordHeader, payload);
}

// The WPILib CANPort name for a REVLib bus ID (see CANPorts.fromBusId)
inline std::string BusName(int32_t busId) {
    if (busId >= 0 && busId <= 4) return std::format("CAN_S{}", busId);
    if (busId >= 5 && busId <= 24) return std::format("CAN_D{}", busId - 5);
    return std::format("CAN_{}", busId);
}

inline void AppendBusTableRecord(std::vector<uint8_t>& out,
                                 const std::vector<uint8_t>& busIds) {
    std::vector<uint8_t> payload;
    for (uint8_t bus : busIds) {
        payload.push_back(bus);
        AppendShortString(payload, BusName(bus));
    }
    AppendRecord(out, kRecordBusTable, payload);
}

// The firmware table, one entry per bus and CAN message ID
class FirmwareTable {
public:
    explicit FirmwareTable(size_t maxEntries) : m_maxEntries{maxEntries} {}

    // Adds or replaces an entry. Returns true if the table changed.
    bool Update(uint8_t bus, uint32_t messageId, const uint8_t* data,
                uint8_t dataSize) {
        const size_t n = std::min<size_t>(dataSize, kMaxFrameData);
        std::vector<uint8_t> bytes(data, data + n);
        for (auto& entry : m_entries) {
            if (entry.bus == bus && entry.messageId == messageId) {
                if (entry.data == bytes) return false;
                entry.data = std::move(bytes);
                return true;
            }
        }
        if (m_entries.size() >= m_maxEntries) return false;
        m_entries.push_back({bus, messageId, std::move(bytes)});
        return true;
    }

    size_t Size() const { return m_entries.size(); }
    void Clear() { m_entries.clear(); }

    void AppendRecordTo(std::vector<uint8_t>& out) const {
        std::vector<uint8_t> payload;
        for (const auto& entry : m_entries) {
            payload.push_back(entry.bus);
            AppendLittleEndian(payload, entry.messageId, 4);
            payload.push_back(static_cast<uint8_t>(entry.data.size()));
            payload.insert(payload.end(), entry.data.begin(), entry.data.end());
        }
        AppendRecord(out, kRecordFirmware, payload);
    }

private:
    struct Entry {
        uint8_t bus;
        uint32_t messageId;
        std::vector<uint8_t> data;
    };
    size_t m_maxEntries;
    std::vector<Entry> m_entries;
};

struct Frame {
    uint64_t timeUs;
    uint32_t messageId;
    uint8_t dataSize;
    uint8_t data[kMaxFrameData];
};

// Appends frames from one bus as one or more frame records. Each record's
// base time is its earliest frame; a new record starts when an offset would
// not fit in 16 bits. Sorts frames by time.
inline void AppendFrameRecords(std::vector<uint8_t>& out, uint8_t bus,
                               std::vector<Frame>& frames) {
    std::stable_sort(
        frames.begin(), frames.end(),
        [](const Frame& a, const Frame& b) { return a.timeUs < b.timeUs; });
    std::vector<uint8_t> payload;
    uint64_t base = 0;
    for (const Frame& frame : frames) {
        if (payload.empty() || frame.timeUs - base > kMaxFrameOffsetUs) {
            AppendRecord(out, kRecordFrames, payload);
            payload.clear();
            base = frame.timeUs;
            AppendLittleEndian(payload, base, 8);
            payload.push_back(bus);
        }
        const uint8_t n = static_cast<uint8_t>(
            std::min<size_t>(frame.dataSize, kMaxFrameData));
        AppendLittleEndian(payload, frame.timeUs - base, 2);
        AppendLittleEndian(payload, frame.messageId & 0x1fffffff, 4);
        payload.push_back(n);
        payload.insert(payload.end(), frame.data, frame.data + n);
    }
    AppendRecord(out, kRecordFrames, payload);
}

inline void AppendRobotStateRecord(std::vector<uint8_t>& out, uint64_t timeUs,
                                   int64_t controlWord) {
    std::vector<uint8_t> payload;
    AppendLittleEndian(payload, timeUs, 8);
    AppendLittleEndian(payload, static_cast<uint64_t>(controlWord), 8);
    AppendRecord(out, kRecordRobotState, payload);
}

inline void AppendMatchInfoRecord(std::vector<uint8_t>& out, uint64_t timeUs,
                                  uint8_t matchType, uint16_t matchNumber,
                                  uint8_t replayNumber,
                                  std::string_view eventName) {
    std::vector<uint8_t> payload;
    AppendLittleEndian(payload, timeUs, 8);
    payload.push_back(matchType);
    AppendLittleEndian(payload, matchNumber, 2);
    payload.push_back(replayNumber);
    AppendShortString(payload, eventName);
    AppendRecord(out, kRecordMatchInfo, payload);
}

inline void AppendEventRecord(std::vector<uint8_t>& out, uint64_t timeUs,
                              LoggerEvent event, std::string_view detail = {}) {
    std::vector<uint8_t> payload;
    AppendLittleEndian(payload, timeUs, 8);
    payload.push_back(static_cast<uint8_t>(event));
    AppendShortString(payload, detail);
    AppendRecord(out, kRecordLoggerEvent, payload);
}

struct Diagnostic {
    uint8_t bus;
    DiagnosticKind kind;
    uint32_t count;
};

inline void AppendDiagnosticsRecord(std::vector<uint8_t>& out, uint64_t timeUs,
                                    const std::vector<Diagnostic>& entries) {
    if (entries.empty()) return;
    std::vector<uint8_t> payload;
    AppendLittleEndian(payload, timeUs, 8);
    for (const auto& entry : entries) {
        payload.push_back(entry.bus);
        payload.push_back(static_cast<uint8_t>(entry.kind));
        AppendLittleEndian(payload, entry.count, 4);
    }
    AppendRecord(out, kRecordDiagnostics, payload);
}

// ---------------------------------------------------------------------------
// File names
// ---------------------------------------------------------------------------

inline constexpr std::string_view kTempPrefix = "REV_TBD_";
inline constexpr std::string_view kLogPrefix = "REV_";
inline constexpr std::string_view kLogExtension = ".revlog";

inline bool IsLogFile(const std::filesystem::path& path) {
    const std::string name = path.filename().string();
    return name.starts_with(kLogPrefix) && name.ends_with(kLogExtension) &&
           name.size() > kLogPrefix.size() + kLogExtension.size();
}

// A temp file left behind by an earlier run (never given a date name)
inline bool IsTempLogFile(const std::filesystem::path& path) {
    const std::string name = path.filename().string();
    return name.starts_with(kTempPrefix) && name.ends_with(kLogExtension);
}

inline std::string MakeTempFilename(std::string_view randomHex) {
    return std::format("{}{}{}", kTempPrefix, randomHex, kLogExtension);
}

inline std::string FormatUtc(const std::tm& utc) {
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y%m%d_%H%M%S", &utc);
    return buffer;
}

inline std::string MakeDateFilename(const std::tm& utc) {
    return std::format("{}{}{}", kLogPrefix, FormatUtc(utc), kLogExtension);
}

// Keeps characters that are safe in file names on every platform
inline std::string SanitizeEventName(std::string_view eventName) {
    std::string out;
    for (char c : eventName) {
        const unsigned char u = static_cast<unsigned char>(c);
        if (std::isalnum(u) || c == '-') {
            out.push_back(c);
        } else if (c == ' ' || c == '_') {
            out.push_back('_');
        }
    }
    return out;
}

inline char MatchTypeChar(int32_t matchType) {
    switch (matchType) {
        case 1:
            return 'P';
        case 2:
            return 'Q';
        case 3:
            return 'E';
        default:
            return '_';
    }
}

// Same pattern as WPILib's DataLogManager:
// REV_yyyyMMdd_HHmmss_{event}_{P|Q|E}{match}.revlog
inline std::string MakeMatchFilename(const std::tm& utc,
                                     std::string_view eventName,
                                     int32_t matchType, int32_t matchNumber) {
    return std::format("{}{}_{}_{}{}{}", kLogPrefix, FormatUtc(utc),
                       SanitizeEventName(eventName), MatchTypeChar(matchType),
                       matchNumber, kLogExtension);
}

// Adds a number before the extension, used when a name is already taken:
// REV_20261010_183205.revlog -> REV_20261010_183205_2.revlog
inline std::string AddFilenameSuffix(std::string_view name, int n) {
    const std::filesystem::path path{name};
    return std::format("{}_{}{}", path.stem().string(), n,
                       path.extension().string());
}

// ---------------------------------------------------------------------------
// Log cleanup
// ---------------------------------------------------------------------------

struct LogFileInfo {
    std::filesystem::path path;
    std::filesystem::file_time_type lastWrite;
    uintmax_t size;
};

// Chooses old logs to delete, oldest first, until bytesNeeded would be freed.
// Never selects the file being written or any temp file.
inline std::vector<std::filesystem::path> SelectLogsToDelete(
    std::vector<LogFileInfo> files, const std::filesystem::path& current,
    uintmax_t bytesNeeded) {
    std::erase_if(files, [&](const LogFileInfo& f) {
        return !IsLogFile(f.path) || IsTempLogFile(f.path) ||
               f.path.filename() == current.filename();
    });
    std::sort(files.begin(), files.end(), [](const auto& a, const auto& b) {
        if (a.lastWrite != b.lastWrite) return a.lastWrite < b.lastWrite;
        return a.path.filename() < b.path.filename();
    });
    std::vector<std::filesystem::path> selected;
    uintmax_t freed = 0;
    for (const auto& f : files) {
        if (freed >= bytesNeeded) break;
        selected.push_back(f.path);
        freed += f.size;
    }
    return selected;
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

inline constexpr std::string_view kLogDirectoryKey = "logDirectory=";

// The settings file holds one "key=value" line per setting
inline std::string ParseLogDirectorySetting(std::string_view contents) {
    size_t pos = 0;
    while (pos < contents.size()) {
        size_t end = contents.find('\n', pos);
        if (end == std::string_view::npos) end = contents.size();
        std::string_view line = contents.substr(pos, end - pos);
        if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
        if (line.starts_with(kLogDirectoryKey)) {
            return std::string{line.substr(kLogDirectoryKey.size())};
        }
        pos = end + 1;
    }
    return {};
}

inline std::string FormatLogDirectorySetting(std::string_view directory) {
    return std::format("{}{}\n", kLogDirectoryKey, directory);
}

}  // namespace rev::statuslogger
