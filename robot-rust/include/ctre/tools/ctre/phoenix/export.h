/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#ifndef CTREXPORT

    #if defined(_WIN32) || defined(_WIN64)
        #define CTREXPORT __declspec(dllexport)
    #elif defined(__GNUC__) || __has_attribute(visibility)
        #define CTREXPORT __attribute__((visibility("default")))
    #else
        #define CTREXPORT
    #endif

#endif
