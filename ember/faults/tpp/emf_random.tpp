#include <cassert>
#include <cstddef>
#include <vector>
#include <type_traits>
#include "em_math.hpp"
#include "em_random.hpp"

namespace ember {
namespace fault {

template <FaultClass FM>
ISaboteur<FM>* uniform(const std::vector<ISaboteur<FM>*>& vec) {
    const std::type_identity<FM> tag{};
    std::size_t totalLocations = 0;

    for (auto* saboteur : vec) {
        totalLocations += saboteur->locations(tag);
    }

    if (totalLocations == 0) {
        return nullptr;
    }

    auto selected = ember::math::random::uniform(std::size_t{0}, totalLocations);

    for (auto* saboteur : vec) {
        const auto locations = saboteur->locations(tag);
        if (selected < locations) {
            return saboteur;
        }
        selected -= locations;
    }

    return nullptr;
}

} // namespace fault
} // namespace ember