#include "UIStyleRegistry.h"
#include "../../../../AuraDynamicsEngine/UI/Core/UIErrors.h"

UIResult<void> UIStyleRegistry::RegisterStyle(const AuraID& styleID, const UIStyleDefinition& styleType)
{
    if (styleID.IsEmpty())
    {
        return UIResult<void>(UIError(UIErrors::InvalidID).GetAuraError());
    }

    const auto [iterator, inserted] = styles.emplace(styleID, styleType);

    if (!inserted)
    {
        return UIResult<void>(UIError(UIErrors::DuplicateID).GetAuraError());
    }

    return {};
}

bool UIStyleRegistry::HasStyle(const AuraID& styleID) const noexcept
{
    return styles.find(styleID) != styles.end();
}


const UIStyleDefinition* UIStyleRegistry::FindStyle(const AuraID& styleID) const noexcept
{
    const auto iterator = styles.find(styleID);

    if (iterator == styles.end())
    {
        return nullptr;
    }

    return &iterator->second;
}