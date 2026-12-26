/**
 * @file include\sensus\DRF.h
 * @brief DRF.DLL
 */

#include <sensus/cheader.h>
_C_HEADER_BEGIN

#ifndef _DRF_H
#define _DRF_H 1

#include <sensus/_base.h>

SENSUS_API unsigned long DRF_Init(const wchar_t* activeRegPath);
SENSUS_API int DRF_Deinit(unsigned long hDeviceContext);
SENSUS_API unsigned long DRF_Open(unsigned long hDeviceContext, unsigned long access, unsigned long share);
SENSUS_API int DRF_Close(unsigned long hOpen);
SENSUS_API unsigned long DRF_Read (unsigned long hOpen, void* pBuffer, unsigned long count);
SENSUS_API unsigned long DRF_Write(unsigned long hOpen, const void* pBuffer, unsigned long count);
SENSUS_API unsigned long DRF_Seek (unsigned long hOpen, long amount, unsigned long type);
SENSUS_API int DRF_IOControl(unsigned long hOpen, unsigned long code, unsigned char* pIn,  unsigned long nIn, unsigned char* pOut, unsigned long nOut, unsigned long* pBytesRet);
SENSUS_API void DRF_PowerUp(unsigned long hDeviceContext);
SENSUS_API void DRF_PowerDown(unsigned long hDeviceContext);

#endif

_C_HEADER_END
