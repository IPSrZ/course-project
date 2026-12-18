#pragma once

#include <string>

namespace cyberclub {

// LR5: interface of a behavior object — the billing rule of a session.
// The unit does not decide itself how to charge: it delegates the calculation
// to the policy object. Replacing the policy replaces the behavior.
class IPricingPolicy {
public:
    virtual ~IPricingPolicy() = default;

    // Cost of a session on a unit with the given hourly rate.
    [[nodiscard]] virtual int SessionCost(int hourlyRate, int minutes) const = 0;

    // Human-readable rule name for the demo output.
    [[nodiscard]] virtual std::string Name() const = 0;
};

// Per-minute billing: proportional to time, rounded up to a whole minute.
class PerMinuteBilling final : public IPricingPolicy {
public:
    [[nodiscard]] int SessionCost(int hourlyRate, int minutes) const override;
    [[nodiscard]] std::string Name() const override;
};

// Hourly billing: time rounded UP to whole hours.
class HourlyRoundedBilling final : public IPricingPolicy {
public:
    [[nodiscard]] int SessionCost(int hourlyRate, int minutes) const override;
    [[nodiscard]] std::string Name() const override;
};

// Flat billing: one fixed price no matter how long the session took.
class FixedRateBilling final : public IPricingPolicy {
public:
    explicit FixedRateBilling(int flatPrice);

    [[nodiscard]] int SessionCost(int hourlyRate, int minutes) const override;
    [[nodiscard]] std::string Name() const override;

private:
    int m_flatPrice;
};

}  // namespace cyberclub
