#pragma once

#include "Attempt.hpp"

#include <string>
#include <vector>
#include <cstdint>

namespace replay {

struct Session {
// try get int ids , (can be reauired ndeIDS
    uint64_t id = 0;
    int levelID = 0;
    std::string levelName;
    uint64_t startedAt = 0;
    uint64_t endedAt = 0;
    std::vector<Attempt> attempts;
};

}
