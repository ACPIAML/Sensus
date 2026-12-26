/**
 * @file include\sensus\NStorageLib\NBackupData.h
 * @brief NStorageLib::NBackupData
 */

#ifndef _NSTORAGELIB_BACKUP_DATA_H
#define _NSTORAGELIB_BACKUP_DATA_H 1

#include <stdint.h>
#include <sensus/NStandardLib/NMemory.h>

// this class is virtual :pensive:
class NBackupData {
public:
    NBackupData(NBackupData *param_1);
    NBackupData();
    NBackupData(char *keyName, long param_2, unsigned char param_3);

    // vtable begin (41ebb3cc)
    // MOST ARE UNIMPL
    virtual int FlushInternal();
    virtual int NotifyFlushResult(); // UNIMPL
    virtual int InitialRestoreArea(); // UNIMPL
    virtual int CleanupMaybe(); // UNIMPL
    virtual int OpenKey(const char *keyName, long param_2, unsigned char param_3); // slot 4 (0x10)
    virtual int OpenKey(const char *keyName, NMemory *memory);                     // slot 5 (0x14)
    virtual int OpenKey(const char *keyName);                                      // slot 6 (0x18)
    virtual int CloseKey();
    virtual bool IsOpen();
    virtual int GetKeySize(unsigned long *keySize);
    virtual int Seek(unsigned long offset);
    virtual int Read(void *buffer, unsigned long bufferSize);
    virtual int Write(void *buffer, unsigned long bufferSize);
    virtual int Fill(unsigned char pattern, unsigned long size);
    virtual int ClearKey(unsigned char unk); // UNIMPL
    virtual int Flush(void *UNIMPL); // UNIMPL
    virtual int Restore(unsigned char, void *UNIMPL); // UNIMPL
    virtual int Restore(void *UNIMPL); // UNIMPL
    virtual unsigned long GetCheckSum(unsigned long, unsigned long, int *); // UNIMPL
    virtual unsigned long GetInvCheckSum(unsigned long, unsigned long, int *);
    virtual int DeleteKey(const char *keyName);

private:
    unsigned char _reserved[0x24];
};

static_assert(sizeof(NBackupData) == 0x28, "NBackupData must be 0x28 bytes");

#endif
