#include "place_state.hpp"

namespace cyberclub {

std::string ToString(PlaceState state) {
    switch (state) {
        case PlaceState::Free:
            return "Свободно";
        case PlaceState::Busy:
            return "Занято";
        case PlaceState::Broken:
            return "Сломано";
        case PlaceState::InRepair:
            return "В ремонте";
    }
    return "?";
}

}  // namespace cyberclub
