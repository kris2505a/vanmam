#pragma once

#ifdef _WIN32
    #ifdef VM_SHARED_BUILD
        #define VANMAM_API __declspec(dllexport)
    #else
        #define VANMAM_API __declspec(dllimport)
    #endif
#else
    #define VANMAM_API
#endif