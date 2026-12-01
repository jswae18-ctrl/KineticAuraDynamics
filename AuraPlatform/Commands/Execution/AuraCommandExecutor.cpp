#include "AuraCommandExecutor.h"
#include "../../Core/Error/AuraErrors.h"

AuraResult<void> AuraCommandExecutor::ExecuteCommand(
    const AuraID& commandID,
    const AuraCommandContext& context) const
{
    const AuraResult<void> dispatchResult = commandDispatcher.DispatchCommand(commandID, context);
    if (!dispatchResult.Succeeded())
    {
        return AuraResult<void>(dispatchResult.GetError());
    }

    const HandlerExecution::AuraCommandHandler* foundHandler = registeredHandlers.FindHandler(commandID);
    if (foundHandler == nullptr)
    {
        return AuraResult<void>(AuraError(AuraErrorCode::NotFound));
    }

    return (*foundHandler)(context);
}
