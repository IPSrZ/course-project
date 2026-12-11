#pragma once

#include <string>
#include <string_view>

namespace cyberclub {

class BaseEquipment;

// Zone of the club: units of equipment are placed into zones.
// Copy ctor exists (deep copy needs its own Zone), assignment is not needed.
class Zone {
public:
    explicit Zone(std::string code);
    Zone(const Zone& other);
    ~Zone();

    Zone& operator=(const Zone&) = delete;

    void RenameCode(std::string_view code);
    void Report(const BaseEquipment& item) const;

    [[nodiscard]] const std::string& code() const;

private:
    std::string m_code;
};

}  // namespace cyberclub
