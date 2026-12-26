/**
 * @file tools\NORDumper\BackupData.cpp
 * @brief NBackupData dumper
 */

#include <sensus/monitor.h> // before windows.h, Qt trips over its min and max macros
#include <windows.h>



// while the SDK does support headers and linking to NStorageLib directly...
// it's still in beta and i'm worried about some vtable offsets.
// for now this is hardcoded, tbf.
#define SZ_NBACKUPDATA      0x40
#define OUT_DIR L"\\UH10\\BackupData"
/* WinCE GetProcAddress is Unicode-only (there is no GetProcAddressA), so the
 * exported mangled names must be passed as wide strings. */
#define PROXY_INSTANCE  L"?Instance@NBackupHandlerProxy@@SAPAV1@XZ"
#define GET_AREA_MGR    L"?GetAreaManager@NBackupHandlerProxyBase@@QAAPAVNBackupAreaMng@@E@Z"
#define GET_MAX_KEY     L"?GetMaxKeyNum@NBackupAreaMng@@QAAKXZ"
#define GET_AREA_ID     L"?GetAreaId@NBackupAreaMng@@QAAEXZ"
#define GET_KEYINFO     L"?GetKeyInfo@NBackupAreaMng@@UAAHKPAD@Z"   /* (mgr,index,char*) */
#define BK_CTOR         L"??0NBackupData@@QAA@XZ"
#define BK_DTOR         L"??1NBackupData@@UAA@XZ"
#define BK_OPENKEY      L"?OpenKey@NBackupData@@UAAHPBD@Z"
#define BK_GETSIZE      L"?GetKeySize@NBackupData@@UAAHPAK@Z"
#define BK_SEEK         L"?Seek@NBackupData@@UAAHK@Z"
#define BK_READ         L"?Read@NBackupData@@UAAHPAXK@Z"
#define BK_CLOSEKEY     L"?CloseKey@NBackupData@@UAAHXZ"
#define GetAddress(func, type, symbol) \
    if (!((func) = (type)GetProcAddress(hStorageLib, symbol))) { \
        Monitor::Error("GetProcAddress could not get symbol %ls\n", symbol); \
        return false; \
    }

typedef void*         (*pfn_instance)(void);
typedef void*         (*pfn_getareamgr)(void* proxy, unsigned char idx);
typedef unsigned long (*pfn_getmaxkey)(void* mgr);
typedef unsigned char (*pfn_getareaid)(void* mgr);
typedef int           (*pfn_getkeyinfo)(void* mgr, unsigned long idx, char* outName);
typedef void*         (*pfn_ctor)(void* self);
typedef void          (*pfn_dtor)(void* self);
typedef int           (*pfn_openkey)(void* self, const char* name);
typedef int           (*pfn_getsize)(void* self, unsigned long* out);
typedef int           (*pfn_seek)(void* self, unsigned long pos);
typedef int           (*pfn_read)(void* self, void* buf, unsigned long len);
typedef int           (*pfn_closekey)(void* self);

static pfn_instance   Instance;
static pfn_getareamgr GetAreaMgr;
static pfn_getmaxkey  GetMaxKey;
static pfn_getareaid  GetAreaId;
static pfn_getkeyinfo GetKeyInfo;
static pfn_ctor       BkCtor;
static pfn_dtor       BkDtor;
static pfn_openkey    BkOpenKey;
static pfn_getsize    BkGetSize;
static pfn_seek       BkSeek;
static pfn_read       BkRead;
static pfn_closekey   BkCloseKey;

/* storage library */
HMODULE hStorageLib = NULL;

void DumpKey(unsigned char areaId, const char *name) {
    unsigned long obj[SZ_NBACKUPDATA / 4]; // not char, it has to be aligned
    unsigned long sz = 0;
    unsigned char* buf;
    wchar_t path[MAX_PATH];
    HANDLE hf;
    DWORD wrote;

    memset(obj, 0, sizeof(obj));
    BkCtor(obj);
    
    int r = BkOpenKey(obj, name);
    if (r != 1) {
        Monitor::Error("  Error dumping key \"%s\": BkOpenKey %d\n", name, r);
        BkDtor(obj);
        return;
    }

    BkGetSize(obj, &sz);
    buf = (unsigned char*)malloc(sz ? sz : 1);
    if (!buf) {
        Monitor::Error("  area%02u  %-32s  (malloc of %lu failed)\n", areaId, name, sz);
        BkCloseKey(obj);
        BkDtor(obj);
        return;
    }
    BkSeek(obj, 0);
    if (BkRead(obj, buf, sz) == 1) {
        /* filename: area<NN>_<key>.bin, key sanitized for the filesystem */
        char safe[0x21]; int i;
        for (i = 0; name[i] && i < 0x20; ++i) {
            char c = name[i];
            safe[i] = (c=='\\'||c=='/'||c==':'||c=='*'||c=='?'||c=='"'||c=='<'||c=='>'||c=='|') ? '_' : c;
        }
        safe[i] = 0;
        _snwprintf(path, MAX_PATH, L"%s\\area%02u_%S.bin", OUT_DIR, areaId, safe);
        hf = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
        if (hf != INVALID_HANDLE_VALUE) {
            WriteFile(hf, buf, sz, &wrote, NULL);
            CloseHandle(hf);
            Monitor::Print("  area%02u  %-32s  %lu bytes\n", areaId, name, sz);
        } else {
            Monitor::Error("  area%02u  %-32s  (write failed %lu)\n", areaId, name, GetLastError());
        }
    } else {
        Monitor::Error("  area%02u  %-32s  (read failed)\n", areaId, name);
    }
    free(buf);
    BkCloseKey(obj);
    BkDtor(obj);
}

bool DumpBackupData() {
    hStorageLib = LoadLibraryW(L"NStorageLib.dll");
    if (!hStorageLib) {
        Monitor::Error("LoadLibraryW(\"NStorageLib.dll\") = 0x%08x\n", GetLastError());
        return false;
    }

    CreateDirectoryW(OUT_DIR, NULL);

    GetAddress(Instance, pfn_instance, PROXY_INSTANCE);
    GetAddress(GetAreaMgr, pfn_getareamgr, GET_AREA_MGR);
    GetAddress(GetMaxKey, pfn_getmaxkey, GET_MAX_KEY);
    GetAddress(GetAreaId, pfn_getareaid, GET_AREA_ID);
    GetAddress(GetKeyInfo, pfn_getkeyinfo, GET_KEYINFO);
    GetAddress(BkCtor, pfn_ctor, BK_CTOR);
    GetAddress(BkDtor, pfn_dtor, BK_DTOR);
    GetAddress(BkOpenKey, pfn_openkey, BK_OPENKEY);
    GetAddress(BkGetSize, pfn_getsize, BK_GETSIZE);
    GetAddress(BkSeek, pfn_seek, BK_SEEK);
    GetAddress(BkRead, pfn_read, BK_READ);
    GetAddress(BkCloseKey, pfn_closekey, BK_CLOSEKEY);

    void *proxy = Instance();
    if (!proxy) {
        Monitor::Error("NBackupHandlerProxy::Instance() returned NULL\n");
        return false;
    }
    Monitor::Print("proxy instance @ %p\n", proxy);

    for (int a = 0; a < 64; a++) {
        void *manager = GetAreaMgr(proxy, (unsigned char)a);
        if (!manager) {
            /* GetAreaManager returns NULL once past the last configured area */
            Monitor::Print("no more areas after %d\n", a);
            break;
        }

        unsigned char areaId = GetAreaId(manager);
        unsigned long maxKey = GetMaxKey(manager);

        Monitor::Print("Area %u (id %u): %lu key slots\n", a, areaId, maxKey);
        for (unsigned long i = 0; i < maxKey; i++) {
            char name[0x21] = { 0 };

            /* 1 = valid key; 0 = empty/unused/end slot (normal) -> skip quietly */
            if (GetKeyInfo(manager, i, name) == 1 && name[0]) {
                DumpKey(areaId, name);
            }
        }
    }


    return true;
}