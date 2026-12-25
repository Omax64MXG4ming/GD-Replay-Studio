#pragma once

#include "Attempt.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace replay {

struct Session {
// Welp, can be bettter 
    uint64_t id = 0;
    int levelID = 0;
    std::string levelName;
    bool practiceMode = false;
    uint64_t startedAt = 0;
    uint64_t endedAt = 0;

    std::vector<Attempt> attempts;
 };
}
