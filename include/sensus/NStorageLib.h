/**
 * @file include\sensus\NStorageLib.h
 * @brief NStorageLib
 */

#ifndef _NSTORAGELIB_H
#define _NSTORAGELIB_H 1

#include <sensus/NStorageLib/NBackupData.h>
#include <sensus/NStorageLib/NBlockDevice.h>
#include <sensus/NStorageLib/NBackupKeyInfo.h>
#include <sensus/NStorageLib/NBackupAreaMng.h>
#include <sensus/NStorageLib/NBackupDev.h>

class NStorageLibInitializer {
public:
    NStorageLibInitializer();
    ~NStorageLibInitializer();
    int Initialize();
    int InitializeForSsb();

private:
    unsigned char _reserved[4];
};

static_assert(sizeof(NStorageLibInitializer) == 4, "NStorageLibInitializer must be 4 bytes");

#endif
