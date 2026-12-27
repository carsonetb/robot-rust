/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include <chrono>
#include <thread>

namespace ctre {
namespace phoenix {
namespace platform {

	/**
	 * \param timeUs	How long to yield current thread in microseconds (us).
	 *					If platform cannot honor us resolution, round up to nearest
	 *					value that platform can honor.
	 */
	static inline void SleepUs(int timeUs)
	{
#ifdef ESP_PLATFORM
		/* If the time to sleep is less than 1ms on ESP, make it 1ms so that it's an actual sleep and not a busy-wait */
		if (timeUs < 1000) {
			timeUs = 1000;
		}
#endif
		std::this_thread::sleep_for(std::chrono::microseconds{timeUs});
	}

	/** The raw current time source. */
	std::chrono::steady_clock::duration CurrentTimeRaw();

	/**
	 * Returns the current time of the system, converted to the given duration.
	 * The default duration is in microseconds.
	 *
	 * This time source is typically continuous and monotonic. However, it may
	 * be overridden in simulation to use a non-monotonic, non-continuous source.
	 */
	template <typename DURATION = std::chrono::microseconds>
	static inline auto CurrentTime()
	{
		using namespace std::chrono;
		return duration_cast<DURATION>(CurrentTimeRaw()).count();
	}

	/**
	 * Returns the monotonic time of the system, converted to the given duration.
	 * The default duration is in microseconds.
	 *
	 * This time source is guaranteed to be continuous and monotonic.
	 */
	template <typename DURATION = std::chrono::microseconds>
	static inline auto MonotonicTime()
	{
		using namespace std::chrono;
		return duration_cast<DURATION>(steady_clock::now().time_since_epoch()).count();
	}

} // namespace platform
} // namespace phoenix
} // namespace ctre
