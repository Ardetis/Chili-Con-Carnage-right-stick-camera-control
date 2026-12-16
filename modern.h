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
static const ButtonHook total[] = {
    {0x08b71284, 0x088c73b0, MOD_to_dodge_down},
    {0x08b71300, 0x088c73e4, MOD_to_dodge_press},
    {0x08b71324, 0x088c7424, MOD_to_dodge_release},
    // Leave 0x08b71ee8 native. The branch at 0x08b712e0 supplies run
    // (+0x64), not the dodge ID in the preceding jump's delay slot.
    {0x08b71df8, 0x088c73e4, MOD_to_dodge_press},
    {0x08b71784, 0x088c73e4, MOD_to_dodge_press},
    // The taken branch at 14e0 loads use_powerup in its delay slot.
    // 19c0 loads headshot for a jump elsewhere and never reaches 19c8.
    {0x08b719c8, 0x088c7464, MOD_to_power},
    {0x08b719f8, 0x088c7464, MOD_to_power},
    {0x08b71abc, 0x088c7464, MOD_to_power},
    {0x08b71b38, 0x088c7464, MOD_to_power},
    {0x08b75520, 0x088c73b0, MOD_manual_look},
    {0x08b756cc, 0x088c73b0, MOD_manual_look},
    {0x08b714a4, 0x088c73e4, MOD_to_loco},
    {0x08b73e14, 0x088c73b0, MOD_to_fire},
};
#define TO_FOOT_COUNT (sizeof total / sizeof total[0] - 1)
#define TO_START (to_foot ? 0u : TO_FOOT_COUNT)
#define TO_END (TO_FOOT_COUNT + to_vehicle)
static const ButtonHook custom_calls[] = {
    {0x08b7133c, 0x088c73e4, MOD_custom_jump},
    {0x08b713cc, 0x088c73e4, MOD_custom_prev},
    {0x08b71414, 0x088c73e4, MOD_custom_next},
    {0x08b70ea0, 0x088c73b0, MOD_custom_aim},
    {0x08b70f00, 0x088c73b0, MOD_custom_aim},
    {0x08b714f0, 0x088c73b0, MOD_custom_aim},
    {0x08b71550, 0x088c73e4, MOD_custom_aim_press},
    {0x08b715bc, 0x088c7424, MOD_custom_aim_release},
    {0x08b715ec, 0x088c73b0, MOD_custom_aim},
    {0x08b71034, 0x088c73b0, MOD_custom_shoot},
    {0x08b71c7c, 0x088c73b0, MOD_custom_shoot},
    {0x08b71cd0, 0x088c7424, MOD_custom_release},
    {0x08b71ce8, 0x088c73b0, MOD_custom_shoot},
    {0x08b740c8, 0x088c73e4, MOD_custom_cycle},
    {0x08b73fac, 0x088c7424, MOD_custom_car_release},
};
#define CUSTOM_FOOT_COUNT (sizeof custom_calls / sizeof custom_calls[0] - 2)
#define CUSTOM_START (custom_foot ? 0u : CUSTOM_FOOT_COUNT)
#define CUSTOM_END (CUSTOM_FOOT_COUNT + 2u*custom_vehicle)

// Only substitute the immediate of known load/glyph instructions. The INI
// supplies a validated button index, never code, addresses or raw offsets.
static unsigned bind_word(unsigned pos,unsigned word) {
    static const unsigned short fields[KeyCount]={0x84,0x94,0xbc,0x90,0xc8,0x98,0xfc,0x100,0xac,0xa8};
    static const unsigned short car[KeyCount]={0xa4,0x94,0xb0,0x10c,0xa0,0x98,0xfc,0,0xac,0xa8};
    static const unsigned char icons[KeyCount]={0xa5,0xa2,0xa3,0xa4,0xaf,0xb1,0xb3,0xb5,0xb6,0xbc};
    static const struct { unsigned short pos; unsigned char action, glyph; } map[]={
        {MOD_key_custom_jump,Jump,0},{MOD_key_custom_prev,Previous,0},{MOD_key_custom_next,Next,0},
        {MOD_key_to_dodge_down,Dodge,0},{MOD_key_to_dodge_press,Dodge,0},{MOD_key_to_dodge_release,Dodge,0},
        {MOD_key_custom_aim,Headshot,0},{MOD_key_custom_aim_press,Headshot,0},
        {MOD_key_custom_aim_release,Headshot,0},
        {MOD_key_custom_shoot,FootShoot,0},{MOD_key_custom_release,FootShoot,0},
        {MOD_key_loco,Loco,0},{MOD_key_to_power,Loco,0},{MOD_key_reload_foot,FootReload,0},
        {MOD_glyph_shoot,FootShoot,1},{MOD_glyph_jump,Jump,1},
        {MOD_glyph_previous,Previous,1},{MOD_glyph_next,Next,1},
        {MOD_glyph_dodge,Dodge,1},{MOD_glyph_aim,Headshot,1},{MOD_glyph_loco,Loco,1},
        {MOD_key_throttle,Throttle,0},{MOD_key_decel,Brake,0},{MOD_key_slide,Slide,0},
        {MOD_key_exit,ExitKey,0},{MOD_key_fire,Fire,0},{MOD_key_custom_car_release,Fire,0},
        {MOD_key_reload,CarReload,0},{MOD_key_custom_cycle,Cycle,0},
        {MOD_stunt_key,Stunt,0},{MOD_key_to_stunt_down,Stunt,0},
        {MOD_glyph_throttle,Throttle,1},{MOD_glyph_brake,Brake,1},
        {MOD_glyph_exit,ExitKey,1},{MOD_glyph_stunt,Stunt,1}
    };
    if (custom_foot && vehicle_b && binding[Loco]==KeyTriangle) {
        if (pos==MOD_entry_guard) return 0x00004025u;
        if (pos==MOD_loco_guard) return 0x01604025u; // move t0,t3
    }
    if (custom_vehicle && pos==MOD_fire_guard && binding[Stunt]!=binding[Fire]) return 0;
    for (unsigned i=0;i<sizeof map/sizeof map[0];i++) {
        if (pos!=map[i].pos) continue;
        int drive=map[i].action>=Throttle;
        if (!(drive ? custom_vehicle : custom_foot)) break;
        unsigned k=binding[map[i].action];
        unsigned value=map[i].glyph ? icons[k] : drive ? car[k] : fields[k];
        return (word&0xffff0000u)|value;
    }
    return word;
}

static unsigned to_mismatch(unsigned image) {
    for (unsigned i=CUSTOM_START;i<CUSTOM_END;i++) {
        const ButtonHook *h=&custom_calls[i];
        unsigned pc=AT(image,h->site);
        if (_lw(pc)!=(0x0c000000u|(AT(image,h->original)>>2)) ||
            _lw(pc+4)!=(i<CUSTOM_FOOT_COUNT ? 0x8e64001cu : 0x8e44001cu) ||
            _lw(pc-4)!=0xafa50014u) return pc;
    }
    for (unsigned i=TO_START;i<TO_END;i++) {
        const ButtonHook *h=&total[i];
        unsigned pc=AT(image,h->site);
        int look=h->offset==MOD_manual_look;
        unsigned load=h->offset==MOD_to_fire ? 0x8e44001cu : look ? 0x8e24001cu : 0x8e64001cu;
        if (_lw(pc)!=(0x0c000000u|(AT(image,h->original)>>2)) ||
            _lw(pc+4)!=load || _lw(pc-4)!=(look ? 0xafa500c4u : 0xafa50014u)) return pc;
    }
    return 0;
}
#define EXTRA_CALLS ((modern_controls ? BUTTON_COUNT : 0) + (vehicle_b ? DRIVE_COUNT : 0))
#define HELP_SITE 0x088f3e50u
#define CACHE_SITE 0x088eb664u
#define MARKER_SITE 0x088ec024u
#define PROMPT_COUNT (dynamic_prompts ? ((modern_controls || to_foot || vehicle_b) + 2*vehicle_b) : 0)
static unsigned prompt_mismatch(unsigned image) {
    unsigned pc=AT(image,HELP_SITE);
    if (_lw(pc)!=(0x0c000000u|(AT(image,0x0884dfe0u)>>2)) ||
        _lw(pc+4)!=0x02c02021 || _lw(pc+8)!=0x18400005) return pc;
    pc=AT(image,CACHE_SITE);
    if (vehicle_b && (_lw(pc)!=0x8e250098u || _lw(pc+4)!=0x92260010u ||
        _lw(pc+8)!=0x30b90140u)) return pc;
    pc=AT(image,MARKER_SITE);
    if (vehicle_b && (_lw(pc)!=0x8e240084u || _lw(pc+4)!=0x460d2a42 ||
        _lw(pc+8)!=0x460d7f02)) return pc;
    return 0;
}
#define EXTRA_COUNT (PROMPT_COUNT + EXTRA_CALLS + CUSTOM_END - CUSTOM_START + TO_END - TO_START - (to_foot && vehicle_b) + (vehicle_b ? 2u : 0u) + (vehicle_camera ? 1u : 0u))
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
        if (4*i==MOD_prompt_flags) word=modern_controls | (vehicle_b<<1) | (to_foot<<2) | (to_vehicle<<3);
        if (4*i==MOD_entry_guard && !vehicle_b) word=0x00004025; // move t0,zero
        if (4*i==MOD_stunt_key && to_vehicle) word=0x8e450098; // R
        if (4*i==MOD_read_yaw) word=0x0c000000u|(yaw_fn>>2);
        if (4*i==MOD_read_pitch) word=0x0c000000u|(pitch_fn>>2);
        if (4*i==MOD_center_seconds) word=(Pressure){.f=center_delay_seconds}.bits;
        if (4*i==MOD_center_mode && auto_center) word=0;
        if (custom_foot || custom_vehicle) word=bind_word(4*i,word);
        _sw(word,dest+4*i);
    }
    if (PROMPT_COUNT) {
        _sw(0x0c000000u|((dest+MOD_help_text)>>2),AT(image,HELP_SITE));
        if (vehicle_b) {
            _sw(0x08000000u|((dest+MOD_marker_cache)>>2),AT(image,CACHE_SITE));
            _sw(0x08000000u|((dest+MOD_marker_draw)>>2),AT(image,MARKER_SITE));
        }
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
        if (to_foot && h->offset==MOD_vehicle_loco) continue;
        unsigned offset=to_vehicle && h->offset==MOD_stunt_down ? MOD_to_stunt_down : h->offset;
        _sw(0x0c000000u|((dest+offset)>>2),AT(image,h->site));
    }
    for (unsigned i=CUSTOM_START;i<CUSTOM_END;i++) {
        const ButtonHook *h=&custom_calls[i];
        _sw(0x0c000000u|((dest+h->offset)>>2),AT(image,h->site));
    }
    for (unsigned i=TO_START;i<TO_END;i++) {
        const ButtonHook *h=&total[i];
        _sw(0x0c000000u|((dest+h->offset)>>2),AT(image,h->site));
    }
}

