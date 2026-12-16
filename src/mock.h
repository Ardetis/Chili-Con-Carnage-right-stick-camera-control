// Host-only simulation. The harness stores PSP words in a private byte array.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t u32, SceSize;
typedef uint8_t u8;
typedef struct { u8 bytes[16]; } SceCtrlData;
typedef struct {
    char modname[27], padding[81];
    u32 text_addr,text_size,data_size,bss_size,nsegment,segmentaddr[4],segmentsize[4];
} SceModule2;
typedef int (*STMOD_HANDLER)(SceModule2 *);
#define PSP_MODULE_INFO(...)
#define PSP_O_WRONLY 1
#define PSP_O_RDONLY 2
#define PSP_O_CREAT 4
#define PSP_O_TRUNC 8
#define PSP_O_APPEND 16
static int test_custom;
static int test_to, test_drive_to, test_modern, test_vehicle, test_camera, log_opens;
static int test_prompts=1;
static const char *custom_ini;
static u32 expected_size, origin;
static u8 memory[0x600000], stubs_image[8192], sfo_image[1024];
static int sfo_length, digital, locked, alloc_fail, logged, released;
static u32 STUBS;
#define PSP_MEMORY_PARTITION_USER 2
#define PSP_SMEM_High 1
#define PSP_CTRL_MODE_ANALOG 1
static int sceCtrlGetSamplingMode(int *v) { *v=!digital; return 0; }
static void sceCtrlSetSamplingMode(int v) { assert(v==1); digital=0; }
static int sceKernelAllocPartitionMemory(int p,const char *s,int kind,u32 size,void *a) {
    assert(p==2 && s && kind==1 && size==expected_size && !a);
    return alloc_fail==1 ? -1 : 7;
}
static u32 sceKernelGetBlockHeadAddr(int id) { assert(id==7); return alloc_fail==2 ? origin : alloc_fail==3 ? 0x0bc00000 : STUBS; }
static void sceKernelFreePartitionMemory(int id) { assert(id==7); ++released; }
static int pspSdkDisableInterrupts(void) { assert(!locked); locked=1; return 9; }
static void pspSdkEnableInterrupts(int v) { assert(locked && v==9); locked=0; }

static int writes, flushes, reads, missing_ini, invalid, chained, k1=42;
static SceCtrlData testpad;
static u8 *ptr(u32 a) {
    if (a>=STUBS && a<=STUBS+sizeof stubs_image-4) return stubs_image+(a-STUBS);
    assert(a-origin<=sizeof memory-4);
    return memory+(a-origin);
}
static u32 _lw(u32 a) { u32 v; memcpy(&v,ptr(a),4); return v; }
static u8 _lb(u32 a) { return *ptr(a); }
static void _sw(u32 v,u32 a) { memcpy(ptr(a),&v,4); ++writes; }
static int pspSdkSetK1(int v) { int old=k1; k1=v; return old; }
static int sceCtrlPeekBufferPositive(SceCtrlData *p,int n) {
    assert(k1==0 && n==1); *p=testpad; ++reads; return 1;
}
static int sceIoOpen(const char *p,int flags,int perm) {
    (void)flags; (void)perm;
    assert(!locked);
    if (strstr(p,".ini") && missing_ini) return -1;
    if (strstr(p,"PARAM.SFO")) return 4;
    if (strstr(p,"_custom.ini")) return 5;
    if (strstr(p,".ini")) return 2;
    assert(strstr(p,"ccc_remastered.log"));
    ++log_opens;
    return 3;
}
static int sceIoRead(int fd,void *buf,int n) {
    if (fd==4) { assert(n>=sfo_length); memcpy(buf,sfo_image,sfo_length); return sfo_length; }
    if (fd==5) {
        const char cfg[]="[OnFoot]\nShoot=Square\nShootDodge=Cross\nJump=L\nHeadshot=R\n"
            "Reload=Up\nLoco=Triangle\nPreviousWeapon=Right\nNextWeapon=Left\n"
            "[Vehicle]\nAccelerate=Square\nBrake=Cross\nHandbrake=Triangle\nExit=Circle\n"
            "Shoot=R\nReload=Right\nChangeWeapon=Left\nStuntExit=L+Circle\n";
        assert(n>(int)sizeof cfg);
        memcpy(buf,cfg,sizeof cfg);
        return sizeof cfg-1;
    }
    const char ini[]="[Camera]\r\nHorizontalSensitivity=125\nVerticalSensitivity=80\nInvertX=1\nInvertY=1\nDeadzone=15\n";
    assert(fd==2 && (unsigned)n>=sizeof ini);
    if (custom_ini) {
        assert(strlen(custom_ini)<(unsigned)n);
        strcpy(buf,custom_ini);
        return strlen(custom_ini);
    }
    memcpy(buf,ini,sizeof ini);
    if (test_camera) strcat(buf,"[Camera]\nHoldPitch=1\n");
    if (test_camera && test_modern) strcat(buf,"[Vehicle]\nRightStickCamera=1\nAutoCenter=1\nAutoCenterDelayMs=750\nInvertX=0\nInvertY=1\n");
    else if (test_camera) strcat(buf,"[Vehicle]\nRightStickCamera=1\nAutoCenter=0\n");
    if (test_vehicle) strcat(buf,"[Vehicle]\nLayout=ModernB\n");
    if (test_prompts && (test_vehicle || test_modern || test_to)) strcat(buf,"[Controls]\nDynamicPrompts=1\n");
    if (test_to) strcat(buf,"[Controls]\nLayout=TO\nModernControls=1\n");
    if (test_drive_to) strcat(buf,"[Vehicle]\nLayout=TO\n");
    if (test_custom && test_to) strcat(buf,"[Controls]\nLayout=Custom\n");
    if (test_custom && test_drive_to) strcat(buf,"[Vehicle]\nLayout=Custom\n");
    if (test_modern) strcat(buf,"[Controls]\nModernControls=1\n");
    strcat(buf,"[Plugin]\nActive = 1 ; enabled\nLogging = 0\n");
    return strlen(buf);
}
static void sceIoWrite(int fd,const void *buf,int n) {
    static const char marker[]="Chili Dual Analog v1.5.2 started";
    assert(fd==3 && !locked);
    if (n==(int)sizeof marker-1 && !memcmp(buf,marker,sizeof marker-1)) ++logged;
}
static void sceIoClose(int fd) { (void)fd; }
static void sceKernelDcacheWritebackInvalidateAll(void) { ++flushes; }
static void sceKernelIcacheClearAll(void) { ++flushes; }
static int next(SceModule2 *m) { (void)m; ++chained; return 7; }
static STMOD_HANDLER callback;
static STMOD_HANDLER sctrlHENSetStartModuleHandler(STMOD_HANDLER h) { callback=h; return next; }
static int sceKernelQuerySystemCall(void *f);

