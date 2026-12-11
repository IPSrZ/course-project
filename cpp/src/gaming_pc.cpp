#include "gaming_pc.hpp"

#include "club_exceptions.hpp"

#include <iostream>
#include <utility>

namespace cyberclub {

GamingPC::GamingPC()
    : BaseEquipment{} {
    std::cout << "[ctor] GamingPC default\n";
}

GamingPC::GamingPC(std::string_view title, std::shared_ptr<Zone> zone, std::string_view gpu,
                   int ramGb)
    : BaseEquipment{ title, std::move(zone) }  // base part first, in the init list
    , m_gpu{ gpu }
    , m_ramGb{ ramGb } {
    std::cout << "[ctor] GamingPC: " << title << " (GPU " << m_gpu << ", RAM " << m_ramGb
              << " GB)\n";
}

GamingPC::~GamingPC() {
    std::cout << "[dtor] ~GamingPC: " << (Title().empty() ? "(moved-out)" : Title()) << "\n";
}

int GamingPC::HourlyRate() const {
    return 150;
}

std::string GamingPC::Describe() const {
    // Extends the base method: explicit BaseEquipment::Describe() call
    // (without the BaseEquipment:: prefix it would call itself).
    return BaseEquipment::Describe() + ", GPU " + m_gpu + ", RAM " + std::to_string(m_ramGb)
           + " GB";
}

std::unique_ptr<BaseEquipment> GamingPC::Clone() const {
    return std::make_unique<GamingPC>(*this);  // GamingPC copy ctor
}

std::string GamingPC::Category() const {
    return "gaming PC";  // hides the base version: bound by the VARIABLE type
}

// --- IBookable contract (LR5) ----------------------------------------------

void GamingPC::BookFor(std::string_view visitor) {
    if (!m_bookedBy.empty()) {
        throw AlreadyBookedError{ Title(), m_bookedBy };  // domain rule -> exception
    }
    m_bookedBy = std::string(visitor);
    std::cout << "  [book] " << Title() << " booked for " << visitor << "\n";
}

void GamingPC::CancelBooking() {
    if (m_bookedBy.empty()) {
        throw NotBookedError{ Title() };  // domain rule -> exception
    }
    std::cout << "  [book] booking on " << Title() << " cancelled (was: " << m_bookedBy << ")\n";
    m_bookedBy.clear();
}

bool GamingPC::IsBooked() const {
    return !m_bookedBy.empty();
}

const std::string& GamingPC::gpu() const {
    return m_gpu;
}

int GamingPC::ramGb() const {
    return m_ramGb;
}

}  // namespace cyberclub
