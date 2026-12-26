/**
 * @file include\sensus\NStorageLib\NBlockDevice.h
 * @brief NStorageLib::NBlockDevice
 */

#ifndef _NSTORAGELIB_NBLOCKDEVICE_H
#define _NSTORAGELIB_NBLOCKDEVICE_H 1

#include <windows.h>

/* prettty minimal for now */
class NBlockDevice {
public:
    NBlockDevice();
    NBlockDevice(NBlockDevice *blockDevice);
    ~NBlockDevice();

    int Read(void *buffer, unsigned long bufferSize);
    int Seek(unsigned long offset);
    int Write(void *buffer, unsigned long bufferSize);
    bool IsOpen();
    unsigned long GetSectorSize();
    unsigned long GetSectorNum();
    int Open(LPCWSTR deviceName);
    int Close();

private:
    unsigned char _reserved[0x14];
};

static_assert(sizeof(NBlockDevice) == 0x14, "NBlockDevice must be 0x14 bytes");

#endif
