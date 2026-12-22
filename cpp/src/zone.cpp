#include "zone.hpp"

#include "club_error.hpp"
#include "place.hpp"

#include <algorithm>
#include <sstream>
#include <utility>

namespace cyberclub {

Zone::Zone(std::string name, int comfort)
    : m_name{ std::move(name) }, m_comfort{ comfort } {
    if (m_name.empty()) {
        throw ClubError{ "название зоны не может быть пустым" };
    }
}

void Zone::AddPlace(Place* place) {
    // обе стороны агрегации заполняются вместе (вызывает конструктор места)
    if (std::find(m_places.begin(), m_places.end(), place) == m_places.end()) {
        m_places.push_back(place);
    }
}

Place* Zone::FindFreePlace() {
    // «Не нашли» — нормальный результат (nullptr), не ошибка:
    // клуб сообщит отказ и предложит клиенту бронь.
    for (Place* place : m_places) {
        if (place->IsFree()) {
            return place;
        }
    }
    return nullptr;
}

const std::string& Zone::Name() const {
    return m_name;
}

int Zone::Comfort() const {
    return m_comfort;
}

const std::vector<Place*>& Zone::Places() const {
    return m_places;
}

std::string ToString(const Zone& zone) {
    std::ostringstream os;
    os << zone.Name() << " (комфорт " << zone.Comfort()
       << ", мест: " << zone.Places().size() << ")";
    return os.str();
}

}  // namespace cyberclub
