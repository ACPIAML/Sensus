/**
 * @file include\sensus\NStorageLib\NBackupDev.h
 * @brief NStorageLib::NBackupDev
 */

#ifndef _NSTORAGELIB_NBACKUPDEV_H
#define _NSTORAGELIB_NBACKUPDEV_H 1

/**
 * 2 uses NBackupAreaMngSect
 * 3,4,5 use NBackupAreaMngFlush
 * 6,7,8 use NBackupAreaMngFlush on flushgroup 2
 * 9 uses NBackupAreaMngImage
 * Flash devices are 0xA-0xF
 * SD partitions are 0x10-0x12
 * Flash images are 0x13 and 0x14
 * and Au sets are 0x15 - 0x19 (?)
 */

typedef enum _NBackupDev {
    NBackupDevNone = 0,
    NBackupDevUnknown = 1,
    NBackupDevFlashSect = 2,

    // cyclic are periodically flushed
    NBackupDevFlashCyclic0 = 3,
    NBackupDevFlashCyclic1 = 4,
    NBackupDevFlashCyclic2 = 5,

    // shutdown are flushed on shutdown only
    NBackupDevFlashShutdown0 = 6,
    NBackupDevFlashShutdown1 = 7,
    NBackupDevFlashShutdown2 = 8,

    // image
    NBackupDevImage = 9,

    // flash partitions
    NBackupDevFlashPart0 = 10,
    NBackupDevFlashPart1 = 11,
    NBackupDevFlashPart2 = 12,
    NBackupDevFlashPart3 = 13,
    NBackupDevFlashPart4 = 14,
    NBackupDevFlashPart5 = 15,

    // SD partitions
    NBackupDevSd0 = 16,
    NBackupDevSd1 = 17,
    NBackupdevSd2 = 18,

    // we don't know what these are
    NBackupDevImage2 = 0x13,
    NBackupDevImage3 = 0x14,

    // "AU" images... unknwon...
    NBackupDevAu0 = 0x15,
    NBackupDevAu1 = 0x16,
    NBackupDevAu2 = 0x17,
    NBackupDevAu3 = 0x18,
    NBackupDevAu4 = 0x19,
} NBackupDev;

#endif
