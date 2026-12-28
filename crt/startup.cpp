/**
 * @file crt\startup.cpp
 * @brief WinMain shim thingy
 */

#include <windows.h>

#pragma section(".CRT$XCA", read)
#pragma section(".CRT$XCZ", read)
#pragma section(".CRT$XIA", read)
#pragma section(".CRT$XIZ", read)

typedef void (__cdecl *_PVFV)(void);
typedef int (__cdecl *_PIFV)(void);

// $xca is the start and $xcz is the end on pe for C++ globals
__declspec(allocate(".CRT$XCA")) _PVFV __xc_a[] = { NULL };
__declspec(allocate(".CRT$XCZ")) _PVFV __xc_z[] = { NULL };

// C globals have a different return type tho
__declspec(allocate(".CRT$XIA")) _PIFV __xi_a[] = { NULL};
__declspec(allocate(".CRT$XIZ")) _PIFV __xi_z[] = { NULL};

extern int WINAPI WinMain(HINSTANCE, HINSTANCE, LPWSTR, int);

static void _initterm(_PVFV *first, _PVFV *last) {
    for (; first < last; first++) {
        if (*first) {
            (*first)();
        }
    }
}

static int _initterm_e(_PIFV *first, _PIFV *last) {
    for (; first < last; first++) {
        if (*first) {
            int result = (*first)();
            if (result != 0) {
                return result;
            }
        }
    }

    return 0;
}

extern "C" void WinMainCRTStartup() {
    if (_initterm_e(__xi_a, __xi_z) != 0) {
        ExitProcess(255);
    }

    _initterm(__xc_a, __xc_z);

    ExitProcess(
        WinMain(
            GetModuleHandleW(NULL),
            NULL,
            GetCommandLineW(),
            SW_SHOWNORMAL
        )
    );
}
