#pragma once
#include "modern_code.h"
typedef struct { unsigned site, original, offset; } ButtonHook;
static const ButtonHook buttons[] = {
    {0x08b70ea0,0x088c73b0,MOD_aim_down},
    {0x08b70f00,0x088c73b0,MOD_aim_down},
    {0x08b714f0,0x088c73b0,MOD_aim_down},
    {0x08b71550,0x088c73e4,MOD_aim_press},
    {0x08b715bc,0x088c7424,MOD_aim_release},
    {0x08b715ec,0x088c73b0,MOD_aim_down},
    {0x08b75520,0x088c73b0,MOD_manual_look},
    {0x08b756cc,0x088c73b0,MOD_manual_look},
};
#define BUTTON_COUNT (sizeof buttons / sizeof buttons[0])
static unsigned button_mismatch(unsigned image) {
    for (unsigned i=0;i<BUTTON_COUNT;i++) {
        const ButtonHook *h=&buttons[i];
        unsigned pc=image+(h->site-0x08804000u);
        int look=h->offset==MOD_manual_look;
        if (_lw(pc)!=(0x0c000000 | ((image+(h->original-0x08804000u))>>2)) ||
            _lw(pc+4)!=(look ? 0x8e24001cu : 0x8e64001cu) ||
            _lw(pc-4)!=(look ? 0xafa500c4u : 0xafa50014u)) return pc;
    }
    // Require the native vehicle reload dispatch and L stunt action reads.
    unsigned reload=image+(0x08b74044u-0x08804000u);
    if (_lw(reload)!=0x2406ffd5 || _lw(reload+8)!=(0x0c000000u|((image+0x6cfcc)>>2)) ||
        _lw(reload+12)!=0x8ca40004) return reload;
    unsigned stunt=image+(0x08b73d70u-0x08804000u);
    if (_lw(stunt)!=0x8e4500a0 || _lw(stunt+0x48)!=0x8e4500a0) return stunt;
    return 0;
}
static void install_buttons(unsigned image,unsigned dest) {
    for (unsigned i=0;i<sizeof modern_code/4;i++) {
        unsigned word=modern_code[i];
        if ((word>>26)==2 || (word>>26)==3) word=word-(0x08804000u>>2)+(image>>2);
        _sw(word,dest+4*i);
    }
    for (unsigned i=0;i<BUTTON_COUNT;i++) {
        const ButtonHook *h=&buttons[i];
        _sw(0x0c000000u|((dest+h->offset)>>2),image+(h->site-0x08804000u));
    }
}

