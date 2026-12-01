#pragma once
#include "../AuraCommandContext.h"
#include "../AuraCommandDispatcher.h"
#include "AuraCommandHandlerREG.h"
#include "../../AuraIDS/CoreIDS/AuraID.h"
#include "../../Core/Result/AuraResults.h"

class AuraCommandExecutor final
{
public:
    AuraCommandExecutor(const AuraCommandDispatcher& dispatcher, const AuraCommandHandlerREG& handlerRegistry) noexcept
        : commandDispatcher(dispatcher), registeredHandlers(handlerRegistry)
    {}

    [[nodiscard]] AuraResult<void> ExecuteCommand(const AuraID& commandID, const AuraCommandContext& context) const;

private:
    const AuraCommandDispatcher& commandDispatcher;
    const AuraCommandHandlerREG& registeredHandlers;
};
