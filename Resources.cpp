#include "Resources.hpp"

std::string formatResources(const Resources& r) {
    return
        "Wood: "   + std::to_string(r.wood) +
        "   Stone: "  + std::to_string(r.stone) +
        "   Food: "   + std::to_string(r.food) +
        "   Metals: " + std::to_string(r.metals) +
        "   Pop: "    + std::to_string(r.population) +
        "   Idle: "   + std::to_string(r.idleWorkers);
}
