#include "AuraCommandHandlerREG.h"
#include <utility>
#include "../../Core/Error/AuraErrors.h"

AuraResult<void> AuraCommandHandlerREG::RegisterHandler(
    const AuraID& commandID,
    HandlerExecution::AuraCommandHandler commandHandler)
{
    if (commandID.IsEmpty())
    {
        return AuraResult<void>(AuraError(AuraErrorCode::InvalidIdentity));
    }

    if (!commandHandler)
    {
        return AuraResult<void>(AuraError(AuraErrorCode::InvalidError));
    }

    const auto [iterator, inserted] = handlerRegistry.emplace(commandID, std::move(commandHandler));
    if (!inserted)
    {
        return AuraResult<void>(AuraError(AuraErrorCode::DuplicateRegistration));
    }

    return AuraResult<void>{};
}

bool AuraCommandHandlerREG::HasHandler(const AuraID& commandID) const
{
    return handlerRegistry.find(commandID) != handlerRegistry.end();
}

const HandlerExecution::AuraCommandHandler* AuraCommandHandlerREG::FindHandler(const AuraID& commandID) const
{
    const auto iterator = handlerRegistry.find(commandID);
    if (iterator == handlerRegistry.end())
    {
        return nullptr;
    }

    return &iterator->second;
}
