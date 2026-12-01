#pragma once
#include <functional>
#include "../../Commands/AuraCommandContext.h"
#include "../../Core/Result/AuraResults.h"

namespace Aura::Commands::Execution
{
    using AuraCommandHandler = std::function<AuraResult<void>(const AuraCommandContext&)>;
}
