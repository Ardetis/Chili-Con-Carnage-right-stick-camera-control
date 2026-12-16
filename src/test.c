#define CHILI_HOST_TEST
#include "main.c"
#include "../config.c"
#include <math.h>

static int sceKernelQuerySystemCall(void *f) {
    assert(f==(void *)chiliPressure);
    return invalid ? -1 : 0x3210;
}

static void test(FILE *fp, u32 b) {
    memset(memory,0,sizeof memory); origin=b; game=0; writes=flushes=reads=chained=0;
    SceModule2 m={.modname="another",.text_addr=b+64,.text_size=0x5cbc50,
        .nsegment=2,.segmentaddr={b,b+FIRST_SIZE},.segmentsize={FIRST_SIZE,SECOND_SIZE}};
    assert(!fseek(fp,116,SEEK_SET));
    assert(fread(memory,1,FIRST_SIZE,fp)==FIRST_SIZE);
    for (unsigned i=0;i<COUNT;i++) {
        const Edit *e=&edits[i];
        if (!e->action) continue;
        u32 pc=AT(b,e->pc);
        assert(_lw(pc)==(0x0c000000 | ((mapped(e->original)-REF)>>2)));
        _sw(_lw(pc)+(b>>2),pc);
    }
    for (unsigned i=0;i<DRIVE_COUNT;i++) {
        u32 pc=AT(b,driving[i].site);
        assert(_lw(pc)==(0x0c000000 | ((mapped(driving[i].original)-REF)>>2)));
        _sw(_lw(pc)+(b>>2),pc);
        assert(!drive_mismatch(b) || i+1<DRIVE_COUNT);
    }
    for (unsigned i=0;i<DRIVE_COUNT;i++) {
        u32 pc=AT(b,driving[i].site);
        for (int d=-4;d<=4;d+=4) {
            *ptr(pc+d)^=1; assert(drive_mismatch(b)==pc); *ptr(pc+d)^=1;
        }
    }
    expected_size=16*(actions-1)+(test_to || test_modern || test_vehicle || test_camera ? sizeof modern_code : 0);
    u32 help=AT(b,HELP_SITE),marker=AT(b,MARKER_SITE);
    _sw(_lw(help)+(b>>2),help);
    assert(!prompt_mismatch(b));
    *ptr(help)^=1; assert(prompt_mismatch(b)==help); *ptr(help)^=1;
    int expected=test_custom*(13*test_to+2*test_drive_to)+test_to*(12-test_vehicle)+test_drive_to+test_prompts*((test_to || test_modern || test_vehicle)+2*test_vehicle)+2*test_camera+COUNT+4*(actions-1)+(test_modern ? BUTTON_COUNT : 0)+(test_vehicle ? DRIVE_COUNT+2 : 0)
        +(test_to || test_modern || test_vehicle || test_camera ? sizeof(modern_code)/4 : 0);
    for (unsigned i=0;i<=BUTTON_COUNT;i++) {
        u32 pc=AT(b,i==BUTTON_COUNT ? 0x08b7404c : buttons[i].site);
        assert((_lw(pc)>>26)==3);
        _sw(_lw(pc)+(b>>2),pc);
    }
    for (unsigned i=0;i<=TO_FOOT_COUNT;i++) {
        u32 pc=AT(b,total[i].site);
        u32 jal=0x0c000000u|(AT(b,total[i].original)>>2);
        if (_lw(pc)!=jal) { assert(_lw(pc)==jal-(b>>2)); _sw(jal,pc); }
    }
    for (unsigned i=0;i<CUSTOM_FOOT_COUNT+2;i++) {
        u32 pc=AT(b,custom_calls[i].site);
        u32 jal=0x0c000000u|(AT(b,custom_calls[i].original)>>2);
        if (_lw(pc)!=jal) { assert(_lw(pc)==jal-(b>>2)); _sw(jal,pc); }
    }
    // The direction check must keep querying forward even when dodge is held.
    u32 forward=AT(b,0x08b71ee8);
    assert(_lw(AT(b,0x08b712e4))==0x8e650064u);
    assert(_lw(forward)==(0x0c000000u|((mapped(0x088c73b0)-REF)>>2)));
    _sw(_lw(forward)+(b>>2),forward);
    u32 cam=AT(b,CAMERA_SITE);
    assert(!camera_mismatch(b));
    *ptr(cam)^=1; assert(camera_mismatch(b)==cam); *ptr(cam)^=1;
    u32 steer=AT(b,STEERING_STORE);
    for (unsigned i=0;i<12;i+=4) {
        *ptr(steer+i)^=1; assert(drive_mismatch(b)==steer); *ptr(steer+i)^=1;
    }
    u32 gate=AT(b,FORWARD_GATE);
    *ptr(gate)^=1; assert(drive_mismatch(b)==gate); *ptr(gate)^=1;
    u8 vehicle[0x1af4];
    memcpy(vehicle,ptr(AT(b,0x08b73918)),sizeof vehicle);
    writes=0; load_config(0);
    assert(callback(&m)==7 && chained==1 && !writes);
    strcpy(m.modname,"kapowsystems");
    m.nsegment=1; callback(&m); assert(!writes && !game); m.nsegment=2;
    for (unsigned i=0;i<COUNT;i++) {
        u8 *p=ptr(AT(b,edits[i].pc));
        *p^=1; callback(&m); *p^=1;
        assert(!writes && !game);
        if (edits[i].action) {
            p[4]^=1; callback(&m); p[4]^=1;
            assert(!writes && !game);
        }
    }
    invalid=1; callback(&m); assert(!game && !writes && !flushes);
    invalid=0; alloc_fail=1; callback(&m); assert(!writes && !game);
    alloc_fail=2; released=0; callback(&m); assert(!writes && !game && released==1);
    alloc_fail=3; callback(&m); assert(!writes && !game && released==2);
    alloc_fail=0;
    if (test_modern) for (unsigned i=0;i<BUTTON_COUNT;i++) {
        u8 *p=ptr(AT(b,buttons[i].site));
        *p^=1; callback(&m); *p^=1;
        assert(!game && !writes);
    }
    callback(&m);
    if (test_modern) {
        for (unsigned i=0;i<BUTTON_COUNT;i++) {
            u32 site=buttons[i].site-(europe ? 0x20cc : 0);
            u32 target=STUBS+16*(actions-1)+buttons[i].offset;
            assert(_lw(b+site-REF)==(0x0c000000 | (target>>2)));
        }
        for (unsigned i=0;i<sizeof modern_code/4;i++) {
            u32 word=modern_code[i];
            if ((word>>26)!=2 && (word>>26)!=3) continue;
            u32 target=(word&0x03ffffff)<<2;
            u32 delta=europe ? ((target==0x088eb66c || target==0x088ec02c) ? 0x228 : (target==0x08870fcc || target==0x0884dfe0) ? 0x8c : (target==0x08b73d28 || target==0x08b73c88 || target==0x08b74478 || target==0x08b7491c) ? 0x20cc : 0xac) : 0;
            assert(_lw(STUBS+16*(actions-1)+4*i)==word+((b-REF)>>2)-(delta>>2));
        }
    }
    if (test_prompts && (test_vehicle || test_modern || test_to)) {
        u32 code=STUBS+16*(actions-1);
        assert(_lw(help)==(0x0c000000u|((code+MOD_help_text)>>2)));
        if (test_vehicle) assert(_lw(marker)==(0x08000000u|((code+MOD_marker_draw)>>2)));
        else assert(_lw(marker)==0x8e240084u);
    } else {
        assert(_lw(marker)==0x8e240084u);
        assert(_lw(help)==(0x0c000000u|(AT(b,0x0884dfe0u)>>2)));
    }
    assert(to_foot==test_to && to_vehicle==test_drive_to && modern_controls==test_modern);
    for (unsigned i=TO_START;i<TO_END;i++) {
        u32 pc=AT(b,total[i].site);
        u32 target=STUBS+16*(actions-1)+total[i].offset;
        assert(_lw(pc)==(0x0c000000u|(target>>2)));
        if (total[i].offset==MOD_to_fire) memcpy(vehicle+(pc-AT(b,0x08b73918)),ptr(pc),4);
    }
    assert(custom_foot==(test_custom && test_to) && custom_vehicle==(test_custom && test_drive_to));
    for (unsigned i=CUSTOM_START;i<CUSTOM_END;i++) {
        u32 pc=AT(b,custom_calls[i].site), target=STUBS+16*(actions-1)+custom_calls[i].offset;
        assert(_lw(pc)==(0x0c000000 | (target>>2)));
        if (i>=CUSTOM_FOOT_COUNT) memcpy(vehicle+(pc-AT(b,0x08b73918)),ptr(pc),4);
    }
    if (custom_foot && custom_vehicle) {
        u32 code=STUBS+16*(actions-1);
        assert(_lw(code+MOD_key_custom_aim)==0x8e650098);
        assert(_lw(code+MOD_key_exit)==0x8e45010c);
        assert(_lw(code+MOD_key_custom_cycle)==0x8e4500ac);
        assert(_lw(code+MOD_fire_guard)==0);
        assert((_lw(code+MOD_glyph_exit)&255)==0xa4 && (_lw(code+MOD_glyph_aim)&255)==0xb1);
#ifdef EXPORT_TEST_BINDINGS
        FILE *out=fopen("build/bindings.bin","wb"); assert(out);
        assert(fwrite(ptr(code),1,sizeof modern_code,out)==sizeof modern_code);
        fclose(out);
#endif
    }
    if (test_to) {
        // Both Loco pressure comparisons must follow the press, including
        // the first one reached via the branch-likely at 0x08b714e0.
        u32 code=STUBS+16*(actions-1);
        assert(_lw(AT(b,0x08b714e4))==0x8e6500bcu);
        assert(_lw(AT(b,0x08b719c8))==(0x0c000000u|((code+MOD_to_power)>>2)));
        assert(_lw(AT(b,0x08b719f8))==_lw(AT(b,0x08b719c8)));
        assert(_lw(code+MOD_key_to_power)==_lw(code+MOD_key_loco));
        assert(_lw(code+MOD_key_loco)==(test_custom ? 0x8e6500bcu : 0x8e6500fcu));
    }
    assert(_lw(forward)==(0x0c000000u|(AT(b,0x088c73b0)>>2)));
    assert(hold_pitch==test_camera);
    assert(_lw(AT(b,PITCH_GATE))==(test_camera ? 0x1000ff61u : 0x4502ff61u));
    assert(_lw(AT(b,CACHE_SITE))==((test_prompts && test_vehicle) ?
        (0x08000000u|((STUBS+16*(actions-1)+MOD_marker_cache)>>2)) : 0x8e250098u));
    assert(vehicle_b==test_vehicle && vehicle_camera==test_camera);
    if (test_camera) {
        u32 pc=AT(b,CAMERA_SITE), code=STUBS+16*(actions-1);
        assert(_lw(code+MOD_center_seconds)==(Pressure){.f=test_modern ? .75f : 0.f}.bits);
        assert(auto_center==test_modern && (_lw(code+MOD_center_mode)==0)==auto_center);
        assert(_lw(pc)==(0x08000000u|((code+MOD_drive_camera)>>2)));
        assert(_lw(code+MOD_read_yaw)==(0x0c000000u|((STUBS+16*(driveX-1))>>2)));
        assert(_lw(code+MOD_read_pitch)==(0x0c000000u|((STUBS+16*(driveY-1))>>2)));
        memcpy(vehicle+(pc-AT(b,0x08b73918)),ptr(pc),4);
    }

    if (test_vehicle) {
        assert(_lw(steer)==(0x08000000u|((STUBS+16*(actions-1)+MOD_steering)>>2)));
        memcpy(vehicle+(steer-AT(b,0x08b73918)),ptr(steer),4);
        assert(_lw(gate)==(0x08000000u|((STUBS+16*(actions-1)+MOD_forward_gate)>>2)));
        memcpy(vehicle+(gate-AT(b,0x08b73918)),ptr(gate),4);
    }
    if (test_vehicle) for (unsigned i=0;i<DRIVE_COUNT;i++) {
        u32 pc=AT(b,driving[i].site);
        unsigned offset=driving[i].offset;
        if (test_drive_to && offset==MOD_stunt_down) offset=MOD_to_stunt_down;
        if (test_to && offset==MOD_vehicle_loco) offset=MOD_to_loco;
        u32 target=STUBS+16*(actions-1)+offset;
        assert(_lw(pc)==(0x0c000000 | (target>>2)));
        if (pc>=AT(b,0x08b73918)) memcpy(vehicle+(pc-AT(b,0x08b73918)),ptr(pc),4);
    }
    assert(!memcmp(vehicle,ptr(AT(b,0x08b73918)),sizeof vehicle));
    assert(writes==expected && game==b && flushes==2 && !locked);
    callback(&m); assert(writes==expected);
    for (unsigned i=0;i<COUNT;i++) {
        const Edit *e=&edits[i]; u32 pc=AT(b,e->pc);
        if (e->action) {
            u32 addr=STUBS+16*(e->action-1);
            assert(_lw(pc)==(0x0c000000 | (addr>>2)));
            assert(_lw(pc+4)==(e->action>=mountRight ? 0x8e84001cu : 0x8e24001cu));
            assert(_lw(addr)==(0x24040000u|e->action));
            assert(_lw(addr+4)==(12u|(0x3210u<<6)));
            assert(_lw(addr+8)==0x03e00008 && _lw(addr+12)==0x44820000);
        } else assert(_lw(pc)==e->replacement);
    }
    assert(camera.x==-1.25f && camera.y==-.8f && camera.zone==.15f);
    _sw(1,AT(b,0x08df2650));
    assert(!chiliPressure(0) && !chiliPressure(0xffffffff));
    digital=1; assert(!chiliPressure(up) && !digital && reads==0);
    for (int i=0;i<256;i++) {
        memset(&testpad,i,sizeof testpad);
        float u=(Pressure){.bits=chiliPressure(up)}.f, d=(Pressure){.bits=chiliPressure(down)}.f;
        float l=(Pressure){.bits=chiliPressure(left)}.f, r=(Pressure){.bits=chiliPressure(right)}.f;
        float mx=(Pressure){.bits=chiliPressure(runR)}.f-(Pressure){.bits=chiliPressure(runL)}.f;
        float dx=(Pressure){.bits=chiliPressure(diveR)}.f-(Pressure){.bits=chiliPressure(diveL)}.f;
        float a=axis(i,.15f);
        assert(fabsf(d*d*d-u*u*u+.8f*a)<1e-5f);
        assert(fabsf(r*r-l*l-fmaxf(-1,fminf(1,-1.25f*a)))<1e-5f);
        assert(fabsf(mx-axis(i,.3f))<1e-6f && dx==axis(i,0));
    }
    assert(reads==256 && k1==42);
    *ptr(AT(b,0x08dfb9cc))=1;
    assert(!chiliPressure(up) && !chiliPressure(left) && !chiliPressure(runR) && reads==256);
    for (int i=0;i<256;i++) {
        memset(&testpad,128,sizeof testpad);
        testpad.bytes[10]=i;
        testpad.bytes[11]=255-i;
        float r=(Pressure){.bits=chiliPressure(mountRight)}.f;
        float l=(Pressure){.bits=chiliPressure(mountLeft)}.f;
        float d=(Pressure){.bits=chiliPressure(mountDown)}.f;
        float u=(Pressure){.bits=chiliPressure(mountUp)}.f;
        assert(r-l==fmaxf(-1,fminf(1,-1.25f*axis(i,.15f))));
        assert(d-u==-.8f*axis(255-i,.15f));
    }
    memset(&testpad,128,sizeof testpad);
    testpad.bytes[8]=255; testpad.bytes[9]=0;
    assert(chiliPressure(mountRight)==0x3f800000 && chiliPressure(mountUp)==0x3f800000);
    assert(reads==513);
    assert(vehicle_gain_x==(test_camera && test_modern ? 1.25f : -1.25f));
    assert(vehicle_gain_y==-.8f);
    for (int i=0;i<256;i++) {
        testpad.bytes[10]=i; testpad.bytes[11]=255-i;
        float x=(Pressure){.bits=chiliPressure(driveX)}.f;
        float y=(Pressure){.bits=chiliPressure(driveY)}.f;
        assert(fabsf(x+2.3f*axis(i,.15f)*vehicle_gain_x)<1e-6f);
        assert(fabsf(y-1.1f*axis(255-i,.15f)*vehicle_gain_y)<1e-6f);
    }
    assert(reads==769);
    printf("PASS base %08x stubs %08x, guards, activation, patch words and 256 pad samples\n",b,STUBS);
}
int main(int argc,char **argv) {
    assert(argc==3);
    FILE *sf=fopen(argv[2],"rb"); assert(sf);
    sfo_length=fread(sfo_image,1,sizeof sfo_image,sf);
    fclose(sf);
    int disc=disc_matches(sfo_image,sfo_length);
    assert(disc>0); europe=disc==2;
    assert(!disc_matches(sfo_image,18));
    int mutations=0;
    for (int i=0;i<sfo_length;i++) {
        if (equal_at(sfo_image,sfo_length,i,europe ? "ULES00629" : "ULUS10216") ||
            equal_at(sfo_image,sfo_length,i,europe ? "1.00" : "1.02")) {
            sfo_image[i]^=1; assert(!disc_matches(sfo_image,sfo_length));
            sfo_image[i]^=1; ++mutations;
        }
    }
    assert(mutations==2);
    // A supported version paired with the wrong region must fail closed.
    for (int i=0;i<sfo_length;i++) {
        if (equal_at(sfo_image,sfo_length,i,europe ? "1.00" : "1.02")) {
            sfo_image[i+3]^=2;
            assert(!disc_matches(sfo_image,sfo_length));
            sfo_image[i+3]^=2;
        }
    }
    FILE *f=fopen(argv[1],"rb"); assert(f);
    // Check built-in configuration as well as inverted, unequal INI gains.
    build_tables();
    for (int i=0;i<256;++i) {
        float a=axis(i,.2f);
        float x=(Pressure){.bits=yaw[i]}.f;
        float y=(Pressure){.bits=pitch[i]}.f;
        assert(fabsf(x*fabsf(x)-a)<1e-5f && fabsf(y*y*y-a)<1e-5f);
    }
    assert(!strcmp(load_config(1),"ms0:/PSP/PLUGINS/Chili/ccc_remastered.ini"));
    assert(plugin_active && !plugin_logging);
    assert(!strcmp(load_config(0),"ms0:/seplugins/ccc_remastered.ini"));
    missing_ini=1;
    module_start(0,NULL);
    assert(!callback && !log_opens);
    missing_ini=0;
    custom_ini="[Plugin]\nLogging=0";
    module_start(0,NULL);
    assert(!callback && !log_opens);
    custom_ini="[Plugin]\nActive=0\nLogging=1";
    module_start(0,NULL);
    assert(!callback && logged==1 && log_opens==3);
    custom_ini="[Plugin]\nActive=1\nLogging=1";
    module_start(0,NULL);
    assert(callback && plugin_active && logged==2 && log_opens==7);
    callback=NULL;
    custom_ini="[Plugin]\nActive=2\nLogging=10";
    module_start(0,NULL);
    assert(!callback && !plugin_active && !plugin_logging);
    custom_ini=NULL;
    module_start(0,NULL);
    assert(callback && plugin_active && !plugin_logging);
    STUBS=0x09ff0000; test(f,REF); test(f,REF+0x10000);
    STUBS=0x0bbfe000; test(f,REF);
    STUBS=0x0bc00000-16*(actions-1); test(f,REF); test(f,REF+0x10000);
    test_modern=1; STUBS=0x0bbfe000; test(f,REF); test(f,REF+0x10000);
    test_vehicle=1; test(f,REF); test(f,REF+0x10000);
    test_modern=0; test(f,REF); test(f,REF+0x10000);
    test_camera=1; test_vehicle=0; test(f,REF); test(f,REF+0x10000);
    test_vehicle=test_modern=1; test(f,REF); test(f,REF+0x10000);
    test_prompts=0; test(f,REF); test(f,REF+0x10000);
    test_prompts=test_to=test_drive_to=1; test_modern=0;
    test(f,REF); test(f,REF+0x10000);
    test_drive_to=test_vehicle=test_camera=0; test(f,REF);
    test_to=0; test_drive_to=test_vehicle=test_modern=1; test(f,REF);
    test_custom=1; test(f,REF);
    test_modern=0; test_to=1; test(f,REF+0x10000); test(f,REF);
    test_drive_to=test_vehicle=0; test(f,REF);
    char invalid[]="[OnFoot]\nShoot=R\nShoot=R\n[Vehicle]\nAccelerate=Cross\n";
    custom_foot=custom_vehicle=1; parse_bindings(invalid);
    assert(!custom_foot && !custom_vehicle);
    char overrides[]="[Vehicle]\nInvertX=1\nInvertY=0\nAutoCenterDelayMs=10000\n[Camera]\nInvertY=1";
    parse(overrides);
    assert(vehicle_gain_x==-1 && vehicle_gain_y==1 && camera.x==1 && camera.y==-1 && center_delay_seconds==10);
    char bad_delay[]="[Vehicle]\nAutoCenterDelayMs=10001\nAutoCenterDelayMs=-10\nAutoCenterDelayMs=750ms";
    parse(bad_delay); assert(center_delay_seconds==0);
    char invalid_layout[]="[Vehicle]\nLayout=ModernA";
    parse(invalid_layout); assert(!vehicle_b && !vehicle_camera && auto_center);
    assert(log_opens==7);
    fclose(f);
}


