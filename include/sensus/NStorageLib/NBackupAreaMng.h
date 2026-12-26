/**
 * @file include\sensus\NStorageLib\NBackupAreaMng.h
 * @brief NStorageLib::NBackupAreaMng
 */

#ifndef _NSTORAGELIB_NBACKUPAREAMNG_H
#define _NSTORAGELIB_NBACKUPAREAMNG_H 1

#include <sensus/NStorageLib/NBackupDev.h>
#include <sensus/NStorageLib/NBackupKeyInfo.h>

typedef void NBackupAreaDev;

typedef struct {
    unsigned long unk1;
    unsigned long block_size;
} NBackupAreaInfo;

// WARNING: never value-construct this. The real objects are subclasses
// (NBackupAreaMngSect/Flush/Image/FlashMng/SdMng, 0x54-0xac bytes) created by
// the proxy. Only ever hold an NBackupAreaMng* from
// NBackupHandlerProxy::Instance()->GetAreaManager(index). The ctor below is
// listed for reference; constructing by value corrupts memory.
class NBackupAreaMng {
public:
    NBackupAreaMng(NBackupDev backupDevice, unsigned char areaId);
    ~NBackupAreaMng();

    // name must be 64-bytes long!
    int GetKeyInfo(NBackupAreaDev *backupDevice, char *name);
    int GetKeyInfo(unsigned long backupDevice, char *name);

    int GetRestoreInfo(unsigned char *unknown);

    int Initialize(NBackupAreaMng *manager);
    int Initialize(NBackupAreaInfo *info, unsigned long param_2, unsigned long param_3);
    int Initialize(unsigned char *param_1);
    int Initialize();
    int Initialize(NBackupKeyInfo *keyInfo);
    
    // another form of initialize isn't documented yet.
};

#endif
