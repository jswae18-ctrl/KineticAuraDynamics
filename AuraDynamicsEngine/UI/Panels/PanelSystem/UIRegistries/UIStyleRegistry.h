#pragma once
#include <unordered_map>
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraHasher.h"
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"
#include "../../../../AuraDynamicsEngine/UI/Core/UIResults.h"
#include "../UIStyleDefinitions.h"

class UIStyleRegistry final
{
public:
    UIStyleRegistry() = default;

    [[nodiscard]] UIResult<void> RegisterStyle(const AuraID& styleID, const UIStyleDefinition& styleType);

    [[nodiscard]] bool HasStyle(const AuraID& styleID) const noexcept;

    [[nodiscard]] const UIStyleDefinition* FindStyle(const AuraID& styleID) const noexcept;

private:
    std::unordered_map<AuraID, UIStyleDefinition, AuraHasher> styles;
};