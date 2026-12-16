#pragma once
typedef struct { float x, y, zone; } Camera;
extern Camera camera;
extern float vehicle_gain_x, vehicle_gain_y, center_delay_seconds;
extern int dynamic_prompts;
extern int modern_controls, vehicle_b, vehicle_camera, auto_center;
extern int plugin_active, plugin_logging;
const char *load_config(int emulator);

static inline float axis(int byte, float zone) {
    float x = (byte - 128) / (byte < 128 ? 128.f : 127.f);
    if (x > zone) return (x-zone)/(1-zone);
    if (x < -zone) return (x+zone)/(1-zone);
    return 0;
}
