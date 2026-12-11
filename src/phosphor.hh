// Shared by S0 and S8: clamp and the phosphor-green palette ramp.
#pragma once
#include <stdint.h>

#include "s00_rects.hh"  // rgb()

namespace demo {

inline int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

// phosphor green at brightness b (0..255), then pushed toward white by w (0..255)
inline psyqo::Color phosphor(int b, int w) {
    int r = (b * 45) >> 8, g = b, bl = (b * 60) >> 8;
    r += ((255 - r) * w) >> 9;
    g += ((255 - g) * w) >> 9;
    bl += ((255 - bl) * w) >> 9;
    return rgb(r, g, bl);
}

}  // namespace demo
