#pragma once
#include <cstdint>
#include <optional>
#include <unordered_map>
#include "../../AuraPlatform/AuraIDS/CoreIDS/AuraHasher.h"
#include "../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"
#include "../../AuraPlatform//Core/Result/AuraResults.h"

class AuraMetrics final
{
public:
    AuraMetrics() = default;

    AuraResult<void> IncrementCounter(const AuraID& metricID, std::uint64_t amount = 1);
    AuraResult<void> SetGauge(const AuraID& metricID, double value);

    [[nodiscard]] std::uint64_t GetCounter(const AuraID& metricID) const noexcept;
    [[nodiscard]] std::optional<double> GetGauge(const AuraID& metricID) const noexcept;

    void Reset() noexcept;

private:
    std::unordered_map<AuraID, std::uint64_t, AuraHasher> counters;
    std::unordered_map<AuraID, double, AuraHasher> gauges;
};
