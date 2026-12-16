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
    expected_size=128+(test_modern ? sizeof modern_code : 0);
    int expected=46+(test_modern ? BUTTON_COUNT+sizeof(modern_code)/4 : 0);
    for (unsigned i=0;i<=BUTTON_COUNT;i++) {
        u32 pc=AT(b,i==BUTTON_COUNT ? 0x08b7404c : buttons[i].site);
        assert((_lw(pc)>>26)==3);
        _sw(_lw(pc)+(b>>2),pc);
    }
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
            u32 target=STUBS+128+buttons[i].offset;
            assert(_lw(b+site-REF)==(0x0c000000 | (target>>2)));
        }
        for (unsigned i=0;i<sizeof modern_code/4;i++) {
            u32 word=modern_code[i];
            if ((word>>26)!=2 && (word>>26)!=3) continue;
            u32 target=(word&0x03ffffff)<<2;
            u32 delta=europe ? (target==0x08870fcc ? 0x8c : 0xac) : 0;
            assert(_lw(STUBS+128+4*i)==word+((b-REF)>>2)-(delta>>2));
        }
    }
    assert(!memcmp(vehicle,ptr(AT(b,0x08b73918)),sizeof vehicle));
    assert(writes==expected && game==b && flushes==2 && !locked);
    callback(&m); assert(writes==expected);
    for (unsigned i=0;i<COUNT;i++) {
        const Edit *e=&edits[i]; u32 pc=AT(b,e->pc);
        if (e->action) {
            u32 addr=STUBS+16*(e->action-1);
            assert(_lw(pc)==(0x0c000000 | (addr>>2)));
            assert(_lw(pc+4)==0x8e24001c);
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
    STUBS=0x0bbffb00; test(f,REF);
    STUBS=0x0bbfff80; test(f,REF); test(f,REF+0x10000);
    test_modern=1; STUBS=0x0bbffb00; test(f,REF); test(f,REF+0x10000);
    assert(log_opens==7);
    fclose(f);
}


