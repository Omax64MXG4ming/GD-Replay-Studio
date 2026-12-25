#pragma once
#include <cstdint>

namespace replay {
struct Attempt {
// Welp, I dont know Csn be Work, but, an good idea
    uint64_t id = 0;
    int levelID = 0;
    float progress = 0.f;
    float duration = 0.f;
    bool completed = false;
    bool practiceMode = false;
    uint64_t timestamp = 0;

};

}
