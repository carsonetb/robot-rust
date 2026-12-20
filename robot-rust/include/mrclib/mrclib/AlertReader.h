// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "mrclib/MrcString.h"

typedef void* MRC_AlertReaderHandle;

#define MRC_ALERT_OBSERVATION_HAS_TEXT 1u
#define MRC_ALERT_OBSERVATION_HAS_ACTIVE 2u

#define MRC_ALERT_EVENT_BASELINE 0
#define MRC_ALERT_EVENT_CREATED 1
#define MRC_ALERT_EVENT_TEXT_CHANGED 2
#define MRC_ALERT_EVENT_ACTIVE_CHANGED 3
#define MRC_ALERT_EVENT_REMOVED 4

/** A system-visible alert, including inactive alerts. */
struct MRC_AlertObservation {
    /** Opaque identity; compare the entire key, do not parse it. */
    struct MRC_String key;
    struct MRC_String group;
    struct MRC_String uniqueId;
    struct MRC_String text;
    /** Producer's monotonic activation time in ns; zero means inactive. */
    int64_t lastActiveTime;
    /** Severity in the producer's 0..255 range. */
    int32_t level;
    /** HAS_TEXT / HAS_ACTIVE distinguish missing fields from empty/zero. */
    uint32_t fields;
};

struct MRC_AlertEvent {
    /** One baseline record or live change, applied in array order. */
    int32_t kind;
    /**
     * Event time in nanoseconds in the reader process's monotonic clock domain
     * (undefined epoch, not wall clock). Published timestamps are translated by
     * transport clock synchronization. Without source timing, this is the local
     * observation time. Timestamps can go backwards; array order defines order.
     * BASELINE records describe state, not occurrences, and have a zero
     * timestamp.
     */
    int64_t timestamp;
    /** Full resulting record; REMOVED carries the last observed record. */
    struct MRC_AlertObservation alert;
};

/** Owned result of one consuming read. */
struct MRC_AlertEvents {
    /** Clear the consumer's old state before applying all records, even if
     * empty. */
    int32_t reset;
    /** Pending history was lost; remains set until a successful read. */
    int32_t historyLost;
    struct MRC_AlertEvent* events;
    size_t count;
};

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Creates an independent reader with a bounded change queue (capacity > 0).
 * Does not start communications or claim main robot application ownership.
 * Call MRC_Initialize with your process's name to communicate. Readers may be
 * created before initialization. No callbacks execute in application code.
 *
 * Synchronization automatically queues an initial replacement, then retains
 * subsequent changes even before the first read. Replacement records and the
 * current-state mirror are not charged against the live-change capacity.
 * Definitions with malformed/ambiguous identity or a wrong text field type
 * are excluded. Identity decoding stays inside MrcLib; callers use the
 * structured group, uniqueId, and level and compare the opaque key.
 */
MRC_Status MRC_CALLCONV MRC_AlertReader_Create(size_t capacity,
                                               MRC_AlertReaderHandle* reader);

/**
 * Stops and joins the reader's worker and frees the reader. Caller must ensure
 * no other call on this handle is running or starts during destruction. All
 * other operations on a live reader are thread safe; concurrent consumers share
 * its single cursor. Previously returned results remain valid.
 */
MRC_Status MRC_CALLCONV MRC_AlertReader_Destroy(MRC_AlertReaderHandle reader);

/**
 * Nonblocking consuming read of the pending baseline followed by all queued
 * changes, copied together under one lock. When reset is set, clear the old
 * consumer state first, including when count is zero. Apply the entire result
 * in array order. BASELINE records describe the frozen state at synchronization
 * or overflow; following records preserve subsequent changes, even before the
 * first read. Reading never recaptures a baseline or discards later changes.
 * An empty successful result without reset means no pending changes.
 *
 * historyLost reports dropped history from overflow or reconnect, including
 * before the first read. It survives superseding baselines until a successful
 * read. Initial synchronization alone does not imply lost history.
 *
 * NO_VALUE means unavailable or synchronizing: discard any old synchronized
 * view. Failed reads return a cleared result without allocations. Allocation
 * failure does not advance the cursor or clear pending flags. Calls on a live
 * reader are thread safe; concurrent consumers share its single cursor. Free
 * an earlier result before reusing it as output.
 *
 * ACTIVE_CHANGED covers activation, deactivation, timestamp changes, and loss
 * of the active field; inspect fields and lastActiveTime. Duplicate values do
 * not constitute changes. Removal is distinct from deactivation.
 */
MRC_Status MRC_CALLCONV MRC_AlertReader_ReadEvents(
    MRC_AlertReaderHandle reader, struct MRC_AlertEvents* result);

/**
 * Frees a result and its length-delimited UTF-8 strings. Results survive reader
 * destruction; do not free individual strings or arrays. Accepts NULL, clears
 * its argument, and may be repeated on a cleared result. Free a result before
 * reusing it as an output. Failed reads return no allocations.
 */
void MRC_CALLCONV MRC_AlertReader_FreeEvents(struct MRC_AlertEvents* result);

#ifdef __cplusplus
}  // extern "C"
#endif
