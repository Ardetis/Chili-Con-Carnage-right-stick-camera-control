#ifndef CHILI_HOST_TEST
#include <pspiofilemgr.h>
#endif
#include <string.h>
#include "input.h"

int modern_controls;
int plugin_active, plugin_logging;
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
    int section = 0;
    modern_controls=0;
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
            continue;
        }
        if (!section) continue;
        char *number = strchr(line, '=');
        if (!number) continue;
        *number++ = 0;
        number = trim(number);
        if (section==3) {
            char *key=trim(line);
            int enabled=!strcmp(number,"1");
            if (!strcmp(key,"Active")) plugin_active=enabled;
            else if (!strcmp(key,"Logging")) plugin_logging=enabled;
            continue;
        }
        if (!*number) continue;
        unsigned n = 0;
        while (*number >= '0' && *number <= '9' && n <= 400)
            n = n*10 + (*number++ - '0');
        if (*number) continue;
        char *key = trim(line);
        if (section==2) {
            if (!strcmp(key,"ModernControls") && n<=1) modern_controls=(int)n;
            continue;
        }
        for (unsigned i=0; i<5; ++i)
            if (!strcmp(key,keys[i]) && n <= limits[i]) values[i] = n;
    }
    camera.x = values[0] / (values[3] ? -100.f : 100.f);
    camera.y = values[1] / (values[4] ? -100.f : 100.f);
    camera.zone = values[2] / 100.f;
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
    return path;
}
