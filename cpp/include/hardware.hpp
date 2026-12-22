#pragma once

#include <string>

namespace cyberclub {

// Периферия места: монитор, клавиатура, мышь, наушники. Из описания
// предметной области: «место — это игровой компьютер вместе с периферией».
// Часть композиции «Место -> Периферия, 1 — 1..*»: создаётся для
// конкретного места и отдельно от него не существует.
class Hardware final {
public:
    explicit Hardware(std::string model);

    [[nodiscard]] const std::string& Model() const;

private:
    std::string m_model;
};

}  // namespace cyberclub
