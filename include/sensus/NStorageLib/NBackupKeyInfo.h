/**
 * @file include\sensus\NStorageLib\NBackupKeyInfo.h
 * @brief NStorageLib::NBackupKeyInfo
 */

#ifndef _NSTORAGELIB_NBACKUPKEYINFO_H
#define _NSTORAGELIB_NBACKUPKEYINFO_H 1

typedef struct _NBackupKeyInfo {
    unsigned char areaId;
    unsigned long field_04;
    char keyName[32];
    unsigned char reserved[0x5F];

    unsigned long offset;
    unsigned long size;
    unsigned long blockCount;
} NBackupKeyInfo;

static_assert(sizeof(NBackupKeyInfo) == 0x94);

#endif
