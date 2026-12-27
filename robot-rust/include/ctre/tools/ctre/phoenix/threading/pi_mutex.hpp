/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#ifdef __linux__
#include <pthread.h>
#include <system_error>
#endif

/* This includes lock_guard, scoped_lock, etc. */
#include <mutex>

namespace ctre {

#ifdef __linux__

#ifndef PTHREAD_MUTEX_PRIO_INHERIT_NP
/* @see glibc sysdeps/nptl/pthreadP.h */
#define PTHREAD_MUTEX_PRIO_INHERIT_NP 0x20
#define CTRE_MUST_UNDEF_INHERIT_NP
#endif

/** Implementation of std::mutex with priority inheritance, avoiding priority inversion. */
class pi_mutex {
public:
    using native_handle_type = pthread_mutex_t *;

    constexpr pi_mutex() noexcept = default;
    pi_mutex(pi_mutex const &) = delete;
    pi_mutex &operator=(pi_mutex const &) = delete;

    void lock()
    {
        int const err = pthread_mutex_lock(&_mutex);
        if (err) [[unlikely]] {
            throw std::system_error{err, std::generic_category()};
        }
    }
    bool try_lock() noexcept { return !pthread_mutex_trylock(&_mutex); }
    void unlock() { pthread_mutex_unlock(&_mutex); }

    native_handle_type native_handle() noexcept { return &_mutex; }

private:
    pthread_mutex_t _mutex = {{ __PTHREAD_MUTEX_INITIALIZER(PTHREAD_MUTEX_PRIO_INHERIT_NP) }};
};

/** Implementation of std::recursive_mutex with priority inheritance, avoiding priority inversion. */
class pi_recursive_mutex {
public:
    using native_handle_type = pthread_mutex_t *;

    constexpr pi_recursive_mutex() noexcept = default;
    pi_recursive_mutex(pi_recursive_mutex const &) = delete;
    pi_recursive_mutex &operator=(pi_recursive_mutex const &) = delete;

    void lock()
    {
        int const err = pthread_mutex_lock(&_mutex);
        if (err) [[unlikely]] {
            throw std::system_error{err, std::generic_category()};
        }
    }
    bool try_lock() noexcept { return !pthread_mutex_trylock(&_mutex); }
    void unlock() { pthread_mutex_unlock(&_mutex); }

    native_handle_type native_handle() noexcept { return &_mutex; }

private:
    pthread_mutex_t _mutex = {{ __PTHREAD_MUTEX_INITIALIZER(PTHREAD_MUTEX_PRIO_INHERIT_NP | PTHREAD_MUTEX_RECURSIVE_NP) }};
};

#ifdef CTRE_MUST_UNDEF_INHERIT_NP
#undef PTHREAD_MUTEX_PRIO_INHERIT_NP
#undef CTRE_MUST_UNDEF_INHERIT_NP
#endif

#else

/* Windows doesn't support priority inheritance, and macOS defaults to a PI-safe mutex */
using pi_mutex = std::mutex;
using pi_recursive_mutex = std::recursive_mutex;

#endif  // __linux__

}  // namespace ctre
