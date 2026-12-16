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
// Redirect vehicle actions and the on-foot entry/Loco pair. Other action consumers keep their IDs.
static const ButtonHook driving[] = {
    {0x08b7119c, 0x088c73e4, MOD_vehicle_entry},
    {0x08b714a4, 0x088c73e4, MOD_vehicle_loco},
    {0x08b73dd8, 0x088c73e4, MOD_stunt_press},
    {0x08b73fc4, 0x088c73e4, MOD_reload},
    {0x08b74098, 0x088c73e4, MOD_normal_exit},
    {0x08b740b0, 0x088c73e4, MOD_previous_weapon},
    {0x08b74160, 0x088c7464, MOD_throttle},
    {0x08b741a0, 0x088c7464, MOD_decel},
    {0x08b74548, 0x088c73b0, MOD_slide},
    {0x08b74560, 0x088c73b0, MOD_slide},
    {0x08b74ef0, 0x088c73b0, MOD_stunt_down},
};
#define DRIVE_COUNT (sizeof driving / sizeof driving[0])
#define STEERING_STORE 0x08b74914u
#define FORWARD_GATE 0x08b74470u
#define EXTRA_CALLS ((modern_controls ? BUTTON_COUNT : 0) + (vehicle_b ? DRIVE_COUNT : 0))
#define HELP_SITE 0x088f3e50u
#define MARKER_SITE 0x088ec024u
#define PROMPT_COUNT (dynamic_prompts ? ((modern_controls || vehicle_b) + vehicle_b) : 0)
static unsigned prompt_mismatch(unsigned image) {
    unsigned pc=AT(image,HELP_SITE);
    if (_lw(pc)!=(0x0c000000u|(AT(image,0x0884dfe0u)>>2)) ||
        _lw(pc+4)!=0x02c02021 || _lw(pc+8)!=0x18400005) return pc;
    pc=AT(image,MARKER_SITE);
    if (vehicle_b && (_lw(pc)!=0x8e240084u || _lw(pc+4)!=0x460d2a42 ||
        _lw(pc+8)!=0x460d7f02)) return pc;
    return 0;
}
#define EXTRA_COUNT (PROMPT_COUNT + EXTRA_CALLS + (vehicle_b ? 2u : 0u) + (vehicle_camera ? 1u : 0u))
#define CAMERA_SITE 0x08b73c80u
static unsigned camera_mismatch(unsigned image) {
    unsigned pc=AT(image,CAMERA_SITE);
    return _lw(pc-0x24)==0x8e430044 && _lw(pc-0x20)==0x106004e4 &&
           _lw(pc)==0x46129400 && _lw(pc+4)==0xdba60040 &&
           _lw(pc+8)==0x26500120 && _lw(pc+16)==0x46108bc1 &&
           _lw(pc+0x94)==0xe64d0120 && _lw(pc+0xa8)==0x8e4e0120 ? 0 : pc;
}
static unsigned drive_mismatch(unsigned image) {
    unsigned steer=AT(image,STEERING_STORE);
    if (_lw(steer)!=0xae640030u || _lw(steer+4)!=0x8fa20004u ||
        _lw(steer+8)!=0xae620034u) return steer;
    unsigned gate=AT(image,FORWARD_GATE);
    // The threshold constant address in the delay slot is relocated.
    if (_lw(gate)!=0xc671002cu || (_lw(gate+4)>>16)!=0xc6b0u ||
        _lw(gate+8)!=0x4611803cu) return gate;
    for (unsigned i=0;i<DRIVE_COUNT;i++) {
        const ButtonHook *h=&driving[i];
        unsigned pc=AT(image,h->site);
        int foot=h->offset==MOD_vehicle_entry || h->offset==MOD_vehicle_loco;
        if (_lw(pc)!=(0x0c000000u|(AT(image,h->original)>>2)) ||
            _lw(pc-4)!=0xafa50014u || _lw(pc+4)!=(foot ? 0x8e64001cu : 0x8e44001cu)) return pc;
    }
    return 0;
}
static unsigned button_mismatch(unsigned image) {
    for (unsigned i=0;i<BUTTON_COUNT;i++) {
        const ButtonHook *h=&buttons[i];
        unsigned pc=AT(image,h->site);
        int look=h->offset==MOD_manual_look;
        if (_lw(pc)!=(0x0c000000 | ((AT(image,h->original))>>2)) ||
            _lw(pc+4)!=(look ? 0x8e24001cu : 0x8e64001cu) ||
            _lw(pc-4)!=(look ? 0xafa500c4u : 0xafa50014u)) return pc;
    }
    // Require the native vehicle reload dispatch and L stunt action reads.
    unsigned reload=AT(image,0x08b74044u);
    if (_lw(reload)!=0x2406ffd5 || _lw(reload+8)!=(0x0c000000u|((AT(image,0x08870fccu))>>2)) ||
        _lw(reload+12)!=0x8ca40004) return reload;
    unsigned stunt=AT(image,0x08b73d70u);
    if (_lw(stunt)!=0x8e4500a0 || _lw(stunt+0x48)!=0x8e4500a0) return stunt;
    return 0;
}
static void install_buttons(unsigned image,unsigned dest,unsigned yaw_fn,unsigned pitch_fn) {
    for (unsigned i=0;i<sizeof modern_code/4;i++) {
        unsigned word=modern_code[i];
        if ((word>>26)==2 || (word>>26)==3)
            word=(word&0xfc000000u) | (AT(image,(word&0x03ffffffu)<<2)>>2);
        if (4*i==MOD_prompt_flags) word=modern_controls | (vehicle_b<<1);
        if (4*i==MOD_read_yaw) word=0x0c000000u|(yaw_fn>>2);
        if (4*i==MOD_read_pitch) word=0x0c000000u|(pitch_fn>>2);
        if (4*i==MOD_center_seconds) word=(Pressure){.f=center_delay_seconds}.bits;
        if (4*i==MOD_center_mode && auto_center) word=0;
        _sw(word,dest+4*i);
    }
    if (PROMPT_COUNT) {
        _sw(0x0c000000u|((dest+MOD_help_text)>>2),AT(image,HELP_SITE));
        if (vehicle_b) _sw(0x08000000u|((dest+MOD_marker_draw)>>2),AT(image,MARKER_SITE));
    }
    if (vehicle_camera)
        _sw(0x08000000u|((dest+MOD_drive_camera)>>2),AT(image,CAMERA_SITE));
    if (vehicle_b) {
        _sw(0x08000000u|((dest+MOD_steering)>>2),AT(image,STEERING_STORE));
        _sw(0x08000000u|((dest+MOD_forward_gate)>>2),AT(image,FORWARD_GATE));
    }
    for (unsigned i=0;i<EXTRA_CALLS;i++) {
        unsigned foot=modern_controls ? BUTTON_COUNT : 0;
        const ButtonHook *h=i<foot ? &buttons[i] : &driving[i-foot];
        _sw(0x0c000000u|((dest+h->offset)>>2),AT(image,h->site));
    }
}

