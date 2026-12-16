#ifndef CHILI_HOST_TEST
#include <pspiofilemgr.h>
#endif
#include <string.h>
#include "input.h"

int custom_foot, custom_vehicle;
unsigned char binding[BindingCount];
int hold_pitch;
int dynamic_prompts, to_foot, to_vehicle;
int modern_controls, vehicle_b, vehicle_camera, auto_center;
int plugin_active, plugin_logging;
float vehicle_gain_x, vehicle_gain_y, center_delay_seconds;
Camera camera = { 1.f, 1.f, .2f };

static char *trim(char *s) {
    while (*s == ' ' || *s == '\t') ++s;
    char *end = s + strlen(s);
    while (end > s && (end[-1]==' ' || end[-1]=='\t' || end[-1]=='\r')) --end;
    *end = 0;
    return s;
}

static void parse(char *text) {
    static const char *keys[] = {
        "HorizontalSensitivity", "VerticalSensitivity", "Deadzone", "InvertX", "InvertY"
    };
    const unsigned limits[] = {400,400,95,1,1};
    unsigned values[] = {100,100,20,0,0};
    int vehicle_x=-1, vehicle_y=-1;
    center_delay_seconds=0;
    int section = 0;
    modern_controls=vehicle_b=vehicle_camera=0;
    auto_center=1;
    dynamic_prompts=to_foot=to_vehicle=0;
    custom_foot=custom_vehicle=0;
    hold_pitch=0;
    int named=0;
    if (!strncmp(text,"\xef\xbb\xbf",3)) text += 3;
    while (*text) {
        char *line = text;
        while (*text && *text != '\n') ++text;
        if (*text) *text++ = 0;
        for (char *c=line; *c; ++c) {
            if (*c == ';' || *c == '#') { *c = 0; break; }
        }
        line = trim(line);
        if (*line == '[') {
            section = !strcmp(line, "[Camera]") ? 1 : !strcmp(line, "[Controls]") ? 2 : 0;
            if (!strcmp(line,"[Plugin]")) section=3;
            if (!strcmp(line,"[Vehicle]")) section=4;
            continue;
        }
        if (!section) continue;
        char *number = strchr(line, '=');
        if (!number) continue;
        *number++ = 0;
        number = trim(number);
        if (section==4) {
            char *key=trim(line);
            if (!strcmp(key,"Layout")) {
                custom_vehicle=!strcmp(number,"Custom");
                to_vehicle=!strcmp(number,"TO");
                vehicle_b=to_vehicle || !strcmp(number,"ModernB");
            }
            else if (!strcmp(key,"RightStickCamera")) vehicle_camera=!strcmp(number,"1");
            else if (!strcmp(key,"AutoCenter")) auto_center=strcmp(number,"0")!=0;
            else if (!strcmp(key,"AutoCenterDelayMs") && *number) {
                unsigned ms=0;
                while (*number>='0' && *number<='9' && ms<=10000)
                    ms=ms*10+(*number++-'0');
                if (!*number && ms<=10000) center_delay_seconds=ms/1000.f;
            } else if (!strcmp(number,"0") || !strcmp(number,"1")) {
                if (!strcmp(key,"InvertX")) vehicle_x=*number-'0';
                if (!strcmp(key,"InvertY")) vehicle_y=*number-'0';
            }
            continue;
        }
        if (section==3) {
            char *key=trim(line);
            int enabled=!strcmp(number,"1");
            if (!strcmp(key,"Active")) plugin_active=enabled;
            else if (!strcmp(key,"Logging")) plugin_logging=enabled;
            continue;
        }
        if (section==1 && !strcmp(trim(line),"HoldPitch")) {
            hold_pitch=!strcmp(number,"1");
            continue;
        }
        if (section==2 && !strcmp(trim(line),"Layout")) {
            named=1;
            custom_foot=!strcmp(number,"Custom");
            modern_controls=!strcmp(number,"ModernB");
            to_foot=!strcmp(number,"TO");
            continue;
        }
        if (!*number) continue;
        unsigned n = 0;
        while (*number >= '0' && *number <= '9' && n <= 400)
            n = n*10 + (*number++ - '0');
        if (*number) continue;
        char *key = trim(line);
        if (section==2) {
            if (!strcmp(key,"DynamicPrompts") && n<=1) dynamic_prompts=(int)n;
            if (!named && !strcmp(key,"ModernControls") && n<=1) modern_controls=(int)n;
            continue;
        }
        for (unsigned i=0; i<5; ++i)
            if (!strcmp(key,keys[i]) && n <= limits[i]) values[i] = n;
    }
    camera.x = values[0] / (values[3] ? -100.f : 100.f);
    camera.y = values[1] / (values[4] ? -100.f : 100.f);
    camera.zone = values[2] / 100.f;
    // Older INIs inherit [Camera] inversion when the driving override is absent.
    vehicle_gain_x=vehicle_x<0 ? camera.x : values[0]/(vehicle_x ? -100.f : 100.f);
    vehicle_gain_y=vehicle_y<0 ? camera.y : values[1]/(vehicle_y ? -100.f : 100.f);
}

// Each context is a permutation of distinct physical inputs. Resolve a
// complete section before activating it, so a typo cannot lose an action.
static void parse_bindings(char *text) {
    static const char *names[]={"Shoot","ShootDodge","Jump","Headshot","Reload","Loco",
        "PreviousWeapon","NextWeapon","Accelerate","Brake","Handbrake","Exit","Shoot",
        "Reload","ChangeWeapon","StuntExit"};
    static const char *keys[]={"Cross","Square","Triangle","Circle","L","R","Up","Down","Left","Right"};
    unsigned used[2]={0}, seen=0, bad=0;
    int side=-1;
    if (!strncmp(text,"\xef\xbb\xbf",3)) text+=3;
    while (*text) {
        char *line=text;
        while (*text && *text!='\n') ++text;
        if (*text) *text++=0;
        for (char *p=line;*p;p++) if (*p==';' || *p=='#') { *p=0; break; }
        line=trim(line);
        if (!*line) continue;
        if (*line=='[') {
            side=!strcmp(line,"[OnFoot]") ? 0 : !strcmp(line,"[Vehicle]") ? 1 : -1;
            continue;
        }
        if (side<0) continue;
        char *val=strchr(line,'=');
        if (!val) { bad|=1u<<side; continue; }
        *val++=0;
        line=trim(line); val=trim(val);
        int i=side ? Throttle : 0, end=side ? BindingCount : Throttle;
        while (i<end && strcmp(line,names[i])) i++;
        if (i==end || (seen & (1u<<i))) { bad|=1u<<side; continue; }
        if (i==Stunt) {
            if (strncmp(val,"L+",2)) { bad|=2; continue; }
            val=trim(val+2);
        }
        int k=0;
        while (k<KeyCount && strcmp(val,keys[k])) k++;
        if (k==KeyCount || k==KeyDown || (side ? (k==KeyUp || k==KeyL) :
            (k==KeyCircle || (k==KeyTriangle && i!=FootReload && i!=Loco)))) {
            bad|=1u<<side;
            continue;
        }
        if (i!=Stunt) {
            if (used[side] & (1u<<k)) bad|=1u<<side;
            used[side]|=1u<<k;
        }
        binding[i]=k;
        seen|=1u<<i;
    }
    unsigned foot=(1u<<Throttle)-1, drive=((1u<<BindingCount)-1)^foot;
    custom_foot=custom_foot && !(bad&1) && (seen&foot)==foot;
    custom_vehicle=custom_vehicle && !(bad&2) && (seen&drive)==drive &&
        (binding[Stunt]==binding[Fire] || binding[Stunt]==binding[ExitKey]);
    if (custom_foot) to_foot=1;
    if (custom_vehicle) vehicle_b=to_vehicle=1;
}

const char *load_config(int emulator) {
    plugin_active=0;
    plugin_logging=0;
    const char *path = emulator ? "ms0:/PSP/PLUGINS/Chili/ccc_remastered.ini" :
                                  "ms0:/seplugins/ccc_remastered.ini";
    static char buf[2049];
    int fd = sceIoOpen(path, PSP_O_RDONLY, 0);
    if (fd < 0) return "Missing INI";
    int n = sceIoRead(fd,buf,sizeof buf);
    sceIoClose(fd);
    if (n <= 0 || n >= (int)sizeof buf) return "Invalid INI";
    buf[n] = 0;
    parse(buf);
    if (custom_foot || custom_vehicle) {
        int foot=custom_foot, drive=custom_vehicle;
        fd=sceIoOpen(emulator ? "ms0:/PSP/PLUGINS/Chili/ccc_remastered_custom.ini" :
                                "ms0:/seplugins/ccc_remastered_custom.ini",PSP_O_RDONLY,0);
        n=fd<0 ? -1 : sceIoRead(fd,buf,sizeof buf);
        if (fd>=0) sceIoClose(fd);
        buf[n>0 && n<(int)sizeof buf ? n : 0]=0;
        parse_bindings(buf);
        if (foot!=custom_foot || drive!=custom_vehicle)
            return "Missing or invalid Custom section(s) reverted to Original";
    }
    return path;
}
