/**
 * @file include\sensus\NStandardLib\NMemory.h
 * @brief NMemory
 */

#ifndef _NSTANDARDLIB_NMEMORY_H
#define _NSTANDARDLIB_NMEMORY_H 1

class NMemory {
public:
    NMemory();
    ~NMemory();
    void *Alloc(unsigned long size);
    void Free();
};

#endif
