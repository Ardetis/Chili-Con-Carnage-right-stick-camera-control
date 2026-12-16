#pragma once
#include "../input.h"

// Build signed float bit patterns once. Syscalls only use integer registers.
typedef union { float f; unsigned bits; } Pressure;
static unsigned drive_yaw[256], drive_pitch[256];
static unsigned mounted_x[256], mounted_y[256], mounted_left[256];
static unsigned yaw[256], pitch[256], strafe[256], dive[256];

static unsigned curve(float x, int power) {
    unsigned sign = x < 0 ? 0x80000000u : 0;
    float magnitude = x < 0 ? -x : x;
    if (magnitude == 0) return 0;
    if (magnitude >= 1) return sign | 0x3f800000u;
    if (power == 1) return sign | (Pressure){.f=magnitude}.bits;
    float lo = 0, hi = 1;
    for (int i=0; i<23; ++i) {
        float mid = (lo+hi)*.5f;
        float rate = mid*mid;
        if (power == 3) rate *= mid;
        if (rate < magnitude) lo = mid;
        else hi = mid;
    }
    return sign | (Pressure){.f=(lo+hi)*.5f}.bits;
}

static void build_tables(void) {
    for (int i=0; i<256; ++i) {
        // Signed angular rates in radians per second. No floating point in syscalls.
        drive_yaw[i]=(Pressure){.f=-2.3f*axis(i,camera.zone)*vehicle_gain_x}.bits;
        drive_pitch[i]=(Pressure){.f=1.1f*axis(i,camera.zone)*vehicle_gain_y}.bits;
        mounted_x[i] = curve(axis(i,camera.zone)*camera.x, 1);
        mounted_y[i] = curve(axis(i,camera.zone)*camera.y, 1);
        mounted_left[i] = curve(axis(i,camera.zone), 1);
        yaw[i] = curve(axis(i,camera.zone)*camera.x, 2);
        pitch[i] = curve(axis(i,camera.zone)*camera.y, 3);
        dive[i] = curve(axis(i,0), 1);
        strafe[i] = curve(axis(i,.30f), 1);
    }
}
static inline unsigned half_axis(unsigned bits, unsigned negative) {
    return (bits >> 31) == negative ? bits & 0x7fffffffu : 0;
}
