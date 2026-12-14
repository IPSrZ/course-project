#pragma once

#include "base_equipment.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace cyberclub {

// Gaming PC: a gaming PC IS a unit of club equipment (public inheritance).
class GamingPC : public BaseEquipment {
public:
    GamingPC();
    GamingPC(std::string_view title, std::shared_ptr<Zone> zone, std::string_view gpu, int ramGb);
    ~GamingPC() override;

    // Rule of five: the base part is deep-copied by the base ctor,
    // the fields (std::string, int) copy themselves — defaults are correct.
    GamingPC(const GamingPC&) = default;
    GamingPC& operator=(const GamingPC&) = default;
    GamingPC(GamingPC&&) noexcept = default;
    GamingPC& operator=(GamingPC&&) noexcept = default;

    [[nodiscard]] int HourlyRate() const override;
    [[nodiscard]] std::string Describe() const override;  // extends the base version
    [[nodiscard]] std::unique_ptr<BaseEquipment> Clone() const override;

    [[nodiscard]] const std::string& gpu() const;
    [[nodiscard]] int ramGb() const;

private:
    std::string m_gpu;
    int m_ramGb;
};

}  // namespace cyberclub
