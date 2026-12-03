#pragma once
#include <unordered_map>
#include <string>
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"
#include "../../../../AuraDynamicsEngine/UI/Core/UIResults.h"
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraHasher.h"

class UIResourceRegistry final
{
public:
    UIResourceRegistry() = default;
    
    // Register resource
    [[nodiscard]] UIResult<void> RegisterResource(const AuraID& resourceID, const std::wstring& path);
    
    // bool HasResource
    [[nodiscard]] bool HasResource(const AuraID& resourceID) const noexcept;
    
    // FindResource
    [[nodiscard]] const std::wstring* FindResource(const AuraID& resourceID) const noexcept;
private:
    std::unordered_map<AuraID, std::wstring, AuraHasher> resources;
    
};
