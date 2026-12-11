// Shared by S4, S5 and S7: the serial fps trace.
#pragma once
#include <stdint.h>

#include "demo.hh"
#include "log.hh"

namespace demo {

// Every `window` rendered frames, print rendered frames per music second (112 ticks) tagged with
// the section name, measured over that window. logFrame/logTicks hold the start of the window.
inline void logFps(const Frame& f, const char* tag, uint32_t window, uint32_t& logFrame, uint32_t& logTicks) {
    if (f.frameNo - logFrame >= window) {
        uint32_t dt = f.clock.ticks - logTicks;
        if (logFrame && dt) {
            uint32_t fps10 = (f.frameNo - logFrame) * 1120 / dt;
            DEMO_LOG("%s fps %d.%d at bar %d frac %d\n", tag, int(fps10 / 10), int(fps10 % 10), f.clock.bar,
                              f.clock.frac);
        }
        logFrame = f.frameNo;
        logTicks = f.clock.ticks;
    }
}

}  // namespace demo
