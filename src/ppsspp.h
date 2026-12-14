// SPDX-License-Identifier: GPL-3.0-or-later
// PPSSPP loads the PRX in game memory. Direct calls return pressure in f0
// without the systemctrl callback or a kernel syscall trampoline.
static u32 button_code[sizeof modern_code/4] __attribute__((aligned(64)));
#define DIRECT(name) static float direct_##name(void) { return (Pressure){.bits=chiliPressure(name)}.f; }
DIRECT(up)
DIRECT(down)
DIRECT(left)
DIRECT(right)
DIRECT(diveR)
DIRECT(diveL)
DIRECT(runL)
DIRECT(runR)
#undef DIRECT

static void patch_emulator(u32 base) {
    const u32 targets[actions]={0,(u32)direct_up,(u32)direct_down,
        (u32)direct_left,(u32)direct_right,(u32)direct_diveR,
        (u32)direct_diveL,(u32)direct_runL,(u32)direct_runR};
    if (mismatch(base) || (modern_controls && button_mismatch(base))) return;
    patch_game(base,targets,(u32)button_code);
    sceKernelDcacheWritebackAll();
    sceKernelIcacheInvalidateRange((void*)AT(base,0x08b75500),0x700);
    if (modern_controls) {
        sceKernelIcacheInvalidateRange(button_code,sizeof button_code);
        sceKernelIcacheInvalidateRange((void*)AT(base,0x08b70e80),0x800);
    }
    log_word("Installed ULUS10216 / sites",COUNT+(modern_controls ? BUTTON_COUNT : 0),0);
}

// As in Kethen's GT PSP plugin, locate the game by its module name.
static void start_emulator(void) {
    static SceUID ids[256];
    int count=0;
    if (sceKernelGetModuleIdList(ids,sizeof ids,&count)<0) return;
    for (int i=0;i<count && i<256;++i) {
        SceKernelModuleInfo info={0};
        info.size=sizeof info;
        if (sceKernelQueryModuleInfo(ids[i],&info)<0 ||
            memcmp(info.name,"kapowsystems",sizeof "kapowsystems")) continue;
        u32 base=info.text_addr;
        log_word("Game text",base,0);
        if (base<0x08800000 || base>0x0a000000-0x5fee98 || (base&3)) return;
        if ((base&255)==0x40) base-=0x40;
        install_image(base);
        return;
    }
    log_word("Game module missing",0,0);
}
