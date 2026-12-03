#pragma once
#include <functional>
#include <unordered_map>
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraHasher.h"
#include "../../../Core/UIResults.h"
#include "../UIActionDefinitions.h"

namespace UIActionExecution
{
    using UIActionHandler = std::function<UIResult<void>(const UIActionDefinition&)>;
}

class UIActionRegistry final
{
public:
    UIActionRegistry() = default;

    [[nodiscard]] UIResult<void> RegisterAction(const AuraID& actionID, UIActionExecution::UIActionHandler actionHandler);
    [[nodiscard]] bool HasAction(const AuraID& actionID) const noexcept;
    [[nodiscard]] const UIActionExecution::UIActionHandler* FindAction(const AuraID& actionID) const noexcept;
    [[nodiscard]] UIResult<void> ExecuteAction(const UIActionDefinition& action) const;

private:
    std::unordered_map<AuraID, UIActionExecution::UIActionHandler, AuraHasher> actions;
};