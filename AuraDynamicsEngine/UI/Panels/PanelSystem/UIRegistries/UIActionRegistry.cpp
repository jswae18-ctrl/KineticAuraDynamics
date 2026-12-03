#include "UIActionRegistry.h"
#include "../../../Core/UIErrors.h"
#include <utility>

UIResult<void> UIActionRegistry::RegisterAction(const AuraID& actionID, UIActionExecution::UIActionHandler actionHandler)
{
    if (actionID.IsEmpty())
    {
        return UIResult<void>(UIError(UIErrors::InvalidID).GetAuraError());
    }

    if (!actionHandler)
    {
        return UIResult<void>(UIError(UIErrors::InvalidProperty).GetAuraError());
    }

    const auto [iterator, inserted] = actions.emplace(actionID, std::move(actionHandler));

    if (!inserted)
    {
        return UIResult<void>(UIError(UIErrors::DuplicateID).GetAuraError());
    }

    return {};
}

bool UIActionRegistry::HasAction(const AuraID& actionID) const noexcept
{
    return actions.find(actionID) != actions.end();
}

const UIActionExecution::UIActionHandler* UIActionRegistry::FindAction(const AuraID& actionID) const noexcept
{
    const auto iterator = actions.find(actionID);

    if (iterator == actions.end())
    {
        return nullptr;
    }

    return &iterator->second;
}

UIResult<void> UIActionRegistry::ExecuteAction(const UIActionDefinition& action) const
{
    if (action.actionID.IsEmpty())
    {
        return UIResult<void>(UIError(UIErrors::InvalidID).GetAuraError());
    }

    const UIActionExecution::UIActionHandler* actionHandler = FindAction(action.actionID);

    if (actionHandler == nullptr)
    {
        return UIResult<void>(UIError(UIErrors::NotFound).GetAuraError());
    }

    return (*actionHandler)(action);
}