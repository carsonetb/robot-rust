 /*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix/StatusCodes.h"
#include "ctre/phoenix/export.h"
#include "ctre/phoenix/platform/DeviceType.hpp"
#include "ctre/phoenix/platform/canframe.hpp"
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace ctre {
namespace phoenix {
namespace platform {

    namespace can {
        CTREXPORT int32_t RegisterCANbus(char const *canbus, bool printErr = true);
        CTREXPORT std::string GetCANivoreDevName(char const *canbus);

#ifdef __FIRST_SYSTEMCORE__
        CTREXPORT int32_t SetSystemcoreCANSpeed(CANSpeed speed, char const *canbus, bool printErr = true);
#endif

        CTREXPORT std::vector<std::string> GetCANbusList(void);
        CTREXPORT int32_t CANbus_GetStatus(canbus_status_t &status, char const *canbus, bool printErr = true);
        CTREXPORT int32_t CANbus_SendFrame(uint32_t messageID, uint8_t const *data, uint8_t dataSize, char const *canbus, bool printErr = true);

        // Tx
        CTREXPORT int32_t CANComm_SendMessage(uint32_t messageID, uint8_t const *data, uint8_t dataSize, char const *canbus, bool printErr = true);
        CTREXPORT int32_t CANComm_SendPeriodicMessage(uint32_t messageID, uint8_t const *data, uint8_t dataSize, int32_t periodMs, char const *canbus, bool printErr = true);
        CTREXPORT int32_t CANComm_StopPeriodicMessage(uint32_t messageID, char const *canbus, bool printErr = true);
        // Rx
        CTREXPORT int32_t CANComm_ReceiveMessage(uint32_t messageID, canframe_t &frame, char const *canbus, bool printErr = true);
        CTREXPORT int32_t CANComm_WaitForMessages(std::unordered_set<uint32_t> const &messageIDs, uint16_t timeoutMs, char const *canbus, bool printErr = true);
        // Streams
        CTREXPORT int32_t CANComm_OpenStreamSession(uint32_t *sessionHandle, uint32_t messageID, uint32_t messageIDMask, uint32_t maxMessages, char const *canbus, bool printErr = true);
        CTREXPORT void CANComm_CloseStreamSession(uint32_t sessionHandle, char const *canbus, bool printErr = true);
        CTREXPORT int32_t CANComm_ReadStreamSession(uint32_t sessionHandle, canframe_t *messages, uint32_t messagesToRead, uint32_t *messagesRead, char const *canbus, bool printErr = true);
        // Scheduler
        CTREXPORT int32_t CANComm_GetTxSchedulerStatus(char const *canbus, bool printErr = true);
        // Thread priorities
        CTREXPORT int32_t CANComm_SetRxSchedPriority(int priority, bool useRoundRobin, char const *canbus, bool printErr = true);
        CTREXPORT int32_t CANComm_SetTxSchedPriority(int priority, bool useRoundRobin, char const *canbus, bool printErr = true);
    } // namespace can

    /**
     * Get a stack trace, ignoring the first "offset" symbols.
     *
     * \param offset The number of symbols at the top of the stack to ignore
     */
    CTREXPORT std::string GetStackTrace(int offset);

    CTREXPORT int32_t SimCreate(DeviceType type, char const *canbus, int id);

    CTREXPORT int32_t SimDestroy(DeviceType type, char const *canbus, int id);
    CTREXPORT int32_t SimDestroyAll();

    CTREXPORT int32_t SimSetPhysicsInput(DeviceType type, char const *canbus, int id, std::string_view physicsType, double value);
    CTREXPORT int32_t SimGetPhysicsValue(DeviceType type, char const *canbus, int id, std::string_view physicsType, double &value);
    CTREXPORT int32_t SimGetLastError(DeviceType type, char const *canbus, int id);

    CTREXPORT int32_t ReplayLoadFile(char const *filepath);
    CTREXPORT void ReplayCloseFile();
    CTREXPORT bool ReplayIsFileLoaded();

    CTREXPORT int32_t ReplayPlay();
    CTREXPORT int32_t ReplayPause();
    CTREXPORT int32_t ReplayStop();
    CTREXPORT bool ReplayIsRunning(uint16_t timeoutMs);
    CTREXPORT bool ReplayIsFinished();

    CTREXPORT void ReplaySetSpeed(double speed);
    CTREXPORT int32_t ReplayStepTiming(double stepTimeSeconds);

} // namespace platform
} // namespace phoenix
} // namespace ctre
