#pragma once
#include <functional>
#include "../../Commands/AuraCommandContext.h"
#include "../../Core/Result/AuraResults.h"

namespace HandlerExecution
{
    using AuraCommandHandler = std::function<AuraResult<void>(const AuraCommandContext&)>;
}
