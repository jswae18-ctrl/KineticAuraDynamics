#include "AuraMetrics.h"
#include "../../AuraPlatform/Core/Error/AuraErrors.h"

AuraResult<void> AuraMetrics::IncrementCounter(const AuraID& metricID, std::uint64_t amount)
{
    if (metricID.IsEmpty())
    {
        return AuraResult<void>(AuraError(AuraErrorCode::InvalidIdentity));
    }

    counters[metricID] += amount;
    return {};
}

AuraResult<void> AuraMetrics::SetGauge(const AuraID& metricID, double value)
{
    if (metricID.IsEmpty())
    {
        return AuraResult<void>(AuraError(AuraErrorCode::InvalidIdentity));
    }

    gauges[metricID] = value;
    return {};
}

std::uint64_t AuraMetrics::GetCounter(const AuraID& metricID) const noexcept
{
    const auto iterator = counters.find(metricID);
    if (iterator == counters.end())
    {
        return 0;
    }

    return iterator->second;
}

std::optional<double> AuraMetrics::GetGauge(const AuraID& metricID) const noexcept
{
    const auto iterator = gauges.find(metricID);
    if (iterator == gauges.end())
    {
        return std::nullopt;
    }

    return iterator->second;
}

void AuraMetrics::Reset() noexcept
{
    counters.clear();
    gauges.clear();
}
