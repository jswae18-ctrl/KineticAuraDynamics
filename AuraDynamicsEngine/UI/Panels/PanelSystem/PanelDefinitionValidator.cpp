#include "PanelDefinitionValidator.h"
#include <unordered_map>
#include <unordered_set>
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraHasher.h"

namespace
{
    [[nodiscard]] bool IsValidSize(const UISize& size) noexcept
    {
        return size.width > 0.0f && size.height > 0.0f;
    }

    [[nodiscard]] bool HasValidSizeConstraints(const UISize& minSize, const UISize& maxSize) noexcept
    {
        if (minSize.width < 0.0f || minSize.height < 0.0f ||
            maxSize.width < 0.0f || maxSize.height < 0.0f)
        {
            return false;
        }

        if (maxSize.width > 0.0f && maxSize.width < minSize.width)
        {
            return false;
        }

        if (maxSize.height > 0.0f && maxSize.height < minSize.height)
        {
            return false;
        }

        return true;
    }
}

UIResult<void> PanelDefinitionValidator::Validate(const PanelDefinition& definition)
{
    const std::optional<UIError> error = ValidateDetailed(definition);
    if (error.has_value())
    {
        return UIResult<void>(error->GetAuraError());
    }

    return {};
}

std::optional<UIError> PanelDefinitionValidator::ValidateDetailed(const PanelDefinition& definition)
{
    // 1. Panel identity check (catches default-constructed and empty panel IDs)
    if (definition.panelID.IsEmpty())
    {
        return UIError(UIErrors::InvalidID);
    }

    // 2. Panel geometry and size constraint checks
    if (!IsValidSize(definition.bounds.size) ||
        !HasValidSizeConstraints(definition.minSize, definition.maxSize))
    {
        return UIError(UIErrors::InvalidProperty);
    }

    // 3. First pass: validate element IDs, uniqueness, geometry, and required references
    std::unordered_map<AuraID, const UIElementDefinition*, AuraHasher> elementLookup;
    elementLookup.reserve(definition.elements.size());

    for (const UIElementDefinition& element : definition.elements)
    {
        if (element.elementID.IsEmpty())
        {
            return UIError(UIErrors::InvalidID);
        }

        if (element.elementID == definition.panelID)
        {
            return UIError(UIErrors::DuplicateID);
        }

        const auto [it, inserted] = elementLookup.emplace(element.elementID, &element);
        if (!inserted)
        {
            return UIError(UIErrors::DuplicateID);
        }

        if (element.type == UIElementType::None)
        {
            return UIError(UIErrors::InvalidDefinition);
        }

        if (!IsValidSize(element.bounds.size))
        {
            return UIError(UIErrors::InvalidProperty);
        }

        // Missing reference checks (image asset ID, custom action ID, or empty binding ID)
        if (element.type == UIElementType::Image && element.resource.resourceID.IsEmpty())
        {
            return UIError(UIErrors::InvalidDefinition);
        }

        if (element.localAction.has_value() &&
            element.localAction->type == UIActionType::Custom &&
            element.localAction->actionID.IsEmpty())
        {
            return UIError(UIErrors::InvalidDefinition);
        }

        for (const UIBindingDefinition& binding : element.bindings)
        {
            if (binding.sourceBindingID.IsEmpty() || binding.targetProperty == UIBindTargetProperty::None)
            {
                return UIError(UIErrors::InvalidDefinition);
            }
        }
    }

    // 4. Second pass: verify parent existence (broken hierarchy) and detect cycles
    for (const UIElementDefinition& element : definition.elements)
    {
        if (element.parentID.IsEmpty() || element.parentID == definition.panelID)
        {
            continue;
        }

        if (elementLookup.find(element.parentID) == elementLookup.end())
        {
            return UIError(UIErrors::NotFound);
        }

        std::unordered_set<AuraID, AuraHasher> visitedAncestors;
        visitedAncestors.insert(element.elementID);

        AuraID currentParentID = element.parentID;
        while (!currentParentID.IsEmpty() && currentParentID != definition.panelID)
        {
            if (!visitedAncestors.insert(currentParentID).second)
            {
                return UIError(UIErrors::ValidationFailed);
            }

            const auto parentIterator = elementLookup.find(currentParentID);
            if (parentIterator == elementLookup.end())
            {
                return UIError(UIErrors::NotFound);
            }

            currentParentID = parentIterator->second->parentID;
        }
    }

    return std::nullopt;
}
