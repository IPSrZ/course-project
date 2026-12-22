#include "hardware.hpp"

namespace cyberclub {

Hardware::Hardware(std::string model)
    : m_model{ std::move(model) } {
}

const std::string& Hardware::Model() const {
    return m_model;
}

}  // namespace cyberclub
