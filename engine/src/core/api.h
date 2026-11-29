#pragma once

#if defined(PF_WINDOWS)
    #ifdef VM_SHARED_BUILD
        #define VANMAM_API __declspec(dllexport)
    #else
        #define VANMAM_API __declspec(dllimport)
    #endif
#elif defined(PF_LINUX)
    #if defined(VM_SHARED_BUILD)
        #define VANMAM_API __attribute__((visibility("default")))
    #else
        #define VANMAM_API
    #endif
#endif