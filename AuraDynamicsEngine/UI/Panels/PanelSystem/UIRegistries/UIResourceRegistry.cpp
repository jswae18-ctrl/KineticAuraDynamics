#include "UIResourceRegistry.h"
#include "../../../Core/UIErrors.h"

UIResult<void> UIResourceRegistry::RegisterResource(const AuraID& resourceID, const std::wstring& path)
{
    if (resourceID.IsEmpty())
    {
        return UIResult<void>(UIError(UIErrors::InvalidID).GetAuraError());
    }

    if (path.empty())
    {
        return UIResult<void>(UIError(UIErrors::InvalidProperty).GetAuraError());
    }
    
    const auto [iterator, inserted] = resources.emplace(resourceID, path);

    if (!inserted)
    {
        return UIResult<void>(UIError(UIErrors::DuplicateID).GetAuraError());
    }
    return {};
}

bool UIResourceRegistry::HasResource(const AuraID& resourceID) const noexcept
{
    return resources.find(resourceID) != resources.end();
}

const std::wstring* UIResourceRegistry::FindResource(const AuraID& resourceID) const noexcept
{
    const auto iterator = resources.find(resourceID);
    
    if (iterator == resources.end())
    {
        return nullptr;
    }
    return &iterator->second;
}
