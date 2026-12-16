// SPDX-License-Identifier: GPL-3.0-or-later
// Chili Dual Analog for Adrenaline and PPSSPP. Startup, PRO build and user stub approach informed by
// Kethen/RemasteredControls_GTpsp (Katharine Chui 2023, TheFloW 2018).
// PSP-side Adrenaline plugin. Handler and syscall design after TheFloW's
// RemasteredControls (Kingdom Hearts and Tomb Raider, copyright 2018 TheFloW).
#ifdef CHILI_HOST_TEST
#include "mock.h"
#else
#include <pspsdk.h>
#include <pspkernel.h>
#include <pspctrl.h>
#include <pspsysmem.h>
int sceKernelQuerySystemCall(void *function);
#include <systemctrl.h>
#endif
#include <stddef.h>
#include <string.h>
#include "pressure.h"
// sites.inc and modern.S use USA reference addresses. Each EU code or
// data group moved independently in ULES00629 1.00.
#define REF 0x08804000u
static int europe;
static u32 mapped(u32 pc) {
    if (!europe) return pc;
    if (pc>=0x08b70e80 && pc<=0x08b76440) return pc-0x20cc;
    if (pc>=0x088c73b0 && pc<=0x088c74a4) return pc-0xac;
    if (pc==0x088eb664 || pc==0x088eb66c || pc==0x088ec024 || pc==0x088ec02c || pc==0x088f3e50) return pc-0x228;
    if (pc==0x0884dfe0) return pc-0x8c;
    if (pc==0x08870fcc) return pc-0x8c;
    if (pc>=0x08d99154 && pc<=0x08d9915c) return pc-0x3df8;
    if (pc==0x08dfb9bc || pc==0x08dfb9cc || pc==0x08df2650) return pc-0x3e00;
    return pc;
}
#define AT(base,pc) ((base) + (mapped(pc) - REF))
#define FIRST_SIZE (europe ? 0x5e6270u : 0x5ea098u)
#define SECOND_SIZE (europe ? 0x14e28u : 0x14e00u)
#define INSTALL_LABEL (europe ? "Installed ULES00629 / sites" : "Installed ULUS10216 / sites")
#include "../modern.h"

#include "disc.h"
PSP_MODULE_INFO("ChiliDualAnalog", PSP_MODULE_KERNEL, 1, 5);

_Static_assert(offsetof(SceModule2, text_addr)==0x6c, "Adrenaline module ABI");
_Static_assert(offsetof(SceModule2, segmentaddr)==0x80, "Adrenaline segments");
_Static_assert(sizeof(SceCtrlData)==16, "PSP pad ABI");
static int emulator;
static STMOD_HANDLER previous;
static volatile u32 game;
static u32 snapshot = 0x00808080; // left X, right X, right Y


// No syscall accepts a pointer or a destination from the caller. Only the
// controller driver needs a kernel stack pointer. Restore K1 immediately.
static int peek(SceCtrlData *pad) {
    if (emulator) return sceCtrlPeekBufferPositive(pad,1);
    int k1 = pspSdkSetK1(0);
    int analog=0;
    int n=sceCtrlGetSamplingMode(&analog);
    if (n>=0 && analog!=PSP_CTRL_MODE_ANALOG) {
        sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
        n=0; // wait for a fresh analog sample
    } else if (n>=0) n=sceCtrlPeekBufferPositive(pad,1);
    pspSdkSetK1(k1);
    return n;
}

static u32 chiliUp(void) {
    const u32 base = game;
    SceCtrlData pad;
    u32 value = 0x00808080;
    if (base && !_lw(AT(base,0x08dfb9bc)) && _lw(AT(base,0x08df2650)) &&
        !_lb(AT(base,0x08dfb9cc)) && peek(&pad)>0) {
        const u8 *p = (const u8 *)&pad;
        value = p[8] | ((u32)p[10]<<8) | ((u32)p[11]<<16);
    }
    snapshot = value;
    return half_axis(pitch[value>>16],1);
}
static u32 chiliDown(void)  { return half_axis(pitch[snapshot>>16],0); }
static u32 chiliLeft(void)  { return half_axis(yaw[(snapshot>>8)&255],1); }
static u32 chiliRight(void) { return half_axis(yaw[(snapshot>>8)&255],0); }
static u32 chiliDiveR(void) { return half_axis(dive[snapshot&255],0); }
static u32 chiliDiveL(void) { return half_axis(dive[snapshot&255],1); }
static u32 chiliRunL(void)  { return half_axis(strafe[snapshot&255],1); }
static u32 chiliRunR(void)  { return half_axis(strafe[snapshot&255],0); }

// Separate from the on-foot snapshot. Mounted aim integrates input linearly.
// Use the left stick only when both right axes are inside the deadzone.
static u32 mountedX, mountedY;
static u32 chiliMountRight(void) {
    SceCtrlData pad;
    mountedX=mountedY=0;
    if (peek(&pad)>0) {
        const u8 *p=(const u8 *)&pad;
        mountedX=mounted_x[p[10]];
        mountedY=mounted_y[p[11]];
        if (!mounted_left[p[10]] && !mounted_left[p[11]]) {
            mountedX=mounted_left[p[8]];
            mountedY=mounted_left[p[9]];
        }
    }
    return half_axis(mountedX,0);
}
static u32 chiliMountLeft(void) { return half_axis(mountedX,1); }
static u32 chiliMountDown(void) { return half_axis(mountedY,0); }
static u32 chiliMountUp(void) { return half_axis(mountedY,1); }

// Both axes use one pad sample. No mounted or on-foot fallback while driving.
static u32 drivePitch;
static u32 chiliDriveYaw(void) {
    SceCtrlData pad;
    drivePitch=0;
    if (peek(&pad)<=0) return 0;
    const u8 *p=(const u8 *)&pad;
    drivePitch=drive_pitch[p[11]];
    return drive_yaw[p[10]];
}
static u32 chiliDrivePitch(void) { return drivePitch; }

enum Action { none, up, down, left, right, diveR, diveL, runL, runR, mountRight, mountLeft, mountDown, mountUp, driveX, driveY, actions };
static u32 (*const handlers[actions])(void) = {
    NULL, chiliUp, chiliDown, chiliLeft, chiliRight, chiliDiveR, chiliDiveL,
    chiliRunL, chiliRunR, chiliMountRight, chiliMountLeft, chiliMountDown, chiliMountUp,
    chiliDriveYaw, chiliDrivePitch
};
// Only this integer selector crosses the syscall boundary.
u32 chiliPressure(u32 index) {
    if (!game || index==0 || index>=actions) return 0;
    return handlers[index]();
}

typedef struct { u32 pc, original, replacement; enum Action action; } Edit;
static const Edit edits[] = {
#include "../sites.inc"
};
#define COUNT (sizeof edits/sizeof edits[0])

// Early boot markers also cover failures before the game is identified. No file activity inside input syscalls.
static void log_word(const char *label, u32 v, int first) {
    if (!plugin_logging) return;
    int fd = sceIoOpen("ms0:/PSP/ccc_remastered.log", PSP_O_WRONLY | PSP_O_CREAT |
                       (first ? PSP_O_TRUNC : PSP_O_APPEND), 0777);
    if (fd < 0) return;
    char line[] = " 0x00000000\n";
    for (int i=10; i>=3; --i, v>>=4)
        line[i] = "0123456789ABCDEF"[v&15];
    sceIoWrite(fd,label,strlen(label));
    sceIoWrite(fd,line,sizeof line-1);
    sceIoClose(fd);
}

// Skip only the on-foot idle pitch decay. Keep the native load in the
// branch delay slot and follow the same path as nonzero look input.
#define PITCH_GATE 0x08b76428u
static u32 mismatch(u32 base) {
    u32 gate=AT(base,PITCH_GATE);
    if (hold_pitch && (_lw(gate)!=0x4502ff61u || _lw(gate+4)!=0x8e300120u ||
        _lw(gate-8)!=0x46027832u)) return gate;
    if (_lw(AT(base,0x08d99154))!=0x6f70616b ||
        _lw(AT(base,0x08d99158))!=0x73797377 ||
        _lw(AT(base,0x08d9915c))!=0x736d6574) return AT(base,0x08d99154);
    for (unsigned i=0; i<COUNT; ++i) {
        const Edit *e=&edits[i];
        u32 pc=AT(base,e->pc);
        u32 expected=e->original;
        if (e->action) {
            expected=0x0c000000 | (AT(base,expected)>>2);
            if (e->action>=mountRight) {
                if (_lw(pc-4)!=0xafa50004 || _lw(pc+4)!=0x8e84001c) return pc;
            } else if (_lw(pc-4)!=0xafa500c4 || _lw(pc+4)!=0x8e24001c) return pc;
        }
        if (_lw(pc)!=expected) return pc;
    }
    return 0;
}

// Verify both PT_LOAD ranges before reading even one instruction.
// The loaded text section may start after the first segment's base.
static int supported(const SceModule2 *m) {
    u32 b=m->segmentaddr[0];
    return m->nsegment==2 && !(b&3) && b>=0x08800000 && b<=0x0a000000-0x5fee98 &&
           m->text_addr>=b && m->text_addr<=b+0x40 &&
           m->text_size>=0x375b0c && m->segmentsize[0]>=FIRST_SIZE &&
           m->segmentaddr[1]==b+FIRST_SIZE && m->segmentsize[1]>=SECOND_SIZE;
}

static void patch_game(u32 base, const u32 targets[actions], u32 buttons_addr) {
    if (EXTRA_COUNT) install_buttons(base,buttons_addr,targets[driveX],targets[driveY]);
    if (hold_pitch) _sw(0x1000ff61u,AT(base,PITCH_GATE));
    game=base;
    for (unsigned i=0;i<COUNT;++i) {
        const Edit *e=&edits[i];
        u32 word=e->action ? 0x0c000000 | (targets[e->action]>>2) : e->replacement;
        _sw(word,AT(base,e->pc));
    }
}

static void install_image(u32 base, const SceModule2 *m);
#ifndef CHILI_HOST_TEST
#include "ppsspp.h"
#endif

static void install(SceModule2 *m) {
    u32 base=m->segmentaddr[0];
    log_word("Game text",m->text_addr,0);
    log_word("Text size",m->text_size,0);
    log_word("Segments",m->nsegment,0);
    log_word("Base",base,0);
    log_word("First size",m->segmentsize[0],0);
    log_word("Second base",m->segmentaddr[1],0);
    log_word("Second size",m->segmentsize[1],0);
    install_image(base,m);
}

static void install_image(u32 base, const SceModule2 *m) {
    int disc=check_disc();
    if (disc<=0) {
        log_word(disc<0 ? "SFO unavailable" : "Rejected disc",disc,0);
        return;
    }
    europe=disc==2;
    if (m && !supported(m)) { log_word("Rejected layout",base,0); return; }
    u32 bad=mismatch(base);
    if (bad) { log_word("Rejected signature",bad,0); return; }
    log_word("Verified instruction signatures",COUNT,0);
    log_word("ModernControls / Layout B only",modern_controls,0);
    if (modern_controls && (bad=button_mismatch(base))) {
        log_word("Rejected button signature",bad,0);
        return;
    }
    if (vehicle_b && (bad=drive_mismatch(base))) {
        log_word("Vehicle signature mismatch, keeping original",bad,0);
        vehicle_b=to_vehicle=custom_vehicle=0;
    }
    if ((bad=to_mismatch(base))) { log_word("TO signature mismatch",bad,0); return; }
    log_word("Custom on foot",custom_foot,0);
    log_word("Custom vehicle",custom_vehicle,0);
    log_word("TO on foot",to_foot && !custom_foot,0);
    log_word("TO vehicle",to_vehicle && !custom_vehicle,0);
    log_word("Modern Vehicle B",vehicle_b && !to_vehicle,0);
    if (vehicle_camera && camera_mismatch(base)) {
        log_word("Driving camera signature mismatch",AT(base,CAMERA_SITE),0);
        vehicle_camera=0;
    }
    log_word("Driving camera",vehicle_camera,0);
    if (dynamic_prompts && prompt_mismatch(base)) {
        log_word("HUD signature mismatch",prompt_mismatch(base),0);
        dynamic_prompts=0;
    }
    log_word("Dynamic prompt sites",PROMPT_COUNT,0);
    build_tables();
#ifndef CHILI_HOST_TEST
    if (emulator) {
        patch_emulator(base);
        return;
    }
#endif
    int id=sceKernelQuerySystemCall((void *)chiliPressure);
    if (id<=0 || id>=0xfffff) { log_word("Rejected syscall",id,0); return; }
    // Kethen uses executable stubs in the PSP user partition. Keep all
    // together, with an explicit integer-to-float ABI conversion on return.
    const u32 bytes=(actions-1)*16 + (EXTRA_COUNT ? sizeof modern_code : 0);
    int block=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"ChiliDualAnalog",
                                           PSP_SMEM_High,bytes,NULL);
    if (block<0) { log_word("No stub memory",block,0); return; }
    u32 stubs=(u32)(unsigned long)sceKernelGetBlockHeadAddr(block);
    // Adrenaline can allocate 52 MiB of user RAM from 0x08800000.
    // Only accept the block returned by the user partition allocator.
    if (stubs<0x08800000 || stubs>0x0bc00000-bytes || (stubs&3) ||
        (stubs<base+0x5fee98 && stubs+bytes>base)) {
        sceKernelFreePartitionMemory(block);
        log_word("Rejected stub address",stubs,0);
        return;
    }
    log_word("User stubs",stubs,0);
    int state=pspSdkDisableInterrupts();
    bad=mismatch(base);
    if (!bad) bad=to_mismatch(base);
    if (!bad && modern_controls) bad=button_mismatch(base);
    if (!bad && dynamic_prompts) bad=prompt_mismatch(base);
    if (!bad && vehicle_camera) bad=camera_mismatch(base);
    if (!bad && vehicle_b) bad=drive_mismatch(base);
    if (!bad) {
        u32 targets[actions]={0};
        for (u32 i=1;i<actions;++i) {
            u32 a=stubs+16*(i-1);
            targets[i]=a;
            _sw(0x24040000|i,a);         // addiu a0,zero,selector
            _sw(12u | ((u32)id<<6),a+4); // syscall
            _sw(0x03e00008,a+8);         // jr ra
            _sw(0x44820000,a+12);        // mtc1 v0,f0 (return delay slot)
        }
        patch_game(base,targets,stubs+(actions-1)*16);
        sceKernelDcacheWritebackInvalidateAll();
        sceKernelIcacheClearAll();
    }
    pspSdkEnableInterrupts(state);
    if (bad) {
        sceKernelFreePartitionMemory(block);
        log_word("Changed signature",bad,0);
        return;
    }
    log_word(INSTALL_LABEL,COUNT+EXTRA_COUNT+hold_pitch,0);
}

static int on_start(SceModule2 *m) {
    static unsigned seen;
    if (m && !game) {
        char name[sizeof m->modname+1]={0};
        memcpy(name,m->modname,sizeof m->modname);
        int target=!strcmp(name,"kapowsystems");
        if (target || seen++<24) log_word(name,m->text_addr,0);
        if (target) install(m);
    }
    return previous ? previous(m) : 0;
}
int module_start(SceSize size, void *args) {
    (void)size; (void)args;
#ifndef CHILI_HOST_TEST
    emulator=sceIoDevctl("kemulator:",3,NULL,0,NULL,0)==0;
#endif
    const char *path=load_config(emulator);
    log_word("Chili Dual Analog v1.5.2 started",1,1);
    log_word(path,0,0);
    log_word("Active",plugin_active,0);
    if (!plugin_active) return 0;
#ifndef CHILI_HOST_TEST
    if (emulator) {
        log_word("PPSSPP",1,0);
        start_emulator();
        return 0;
    }
#endif
    previous=sctrlHENSetStartModuleHandler(on_start);
    log_word("Handler registered",previous!=NULL,0);
    return 0;
}
int module_stop(SceSize size,void *args) {
    (void)size; (void)args;
    return -1; // callbacks and stubs must remain resident until cold boot
}
