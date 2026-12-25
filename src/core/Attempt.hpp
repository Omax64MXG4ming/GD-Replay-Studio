#pragma once
#include <cstdint>

namespace replay {
// Changed to my Custmon Modification
enum class AttemptEnd : int {
    Death = 0,
    Restart = 1,
    Completed = 2,
    Quit = 3
  };

struct Attempt {
    uint64_t id = 0;

    uint64_t startedAt = 0;
    uint64_t endedAt = 0;

    float progress = 0.f;
    float duration = 0.f;

    bool completed = false;

    AttemptEnd endReason = AttemptEnd::Quit;
 };
}
