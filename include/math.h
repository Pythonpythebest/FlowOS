#pragma once
#ifndef _MATH_H
#define _MATH_H

#define M_PI 3.14159265358979323846

static inline int abs(int x) {
    return (x < 0) ? -x : x;
}

static inline double fabs(double x) {
    return (x < 0) ? -x : x;
}

static inline int min(int a, int b) {
    return (a < b) ? a : b;
}

static inline int max(int a, int b) {
    return (a > b) ? a : b;
}

static inline double clamp(double v, double min, double max) {
    if (v < min) return min;
    if (v > max) return max;
    return v;
}

#endif
