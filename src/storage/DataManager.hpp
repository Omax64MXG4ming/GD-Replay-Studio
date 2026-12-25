#pragma once
#include "../core/Session.hpp"
#include <vector>
// game Saves Search (.dat dir)
namespace replay {
class DataManager {
public:
    static std::vector<Session> load();
    static void save(
        const std::vector<Session>& sessions
    );
 };
}
