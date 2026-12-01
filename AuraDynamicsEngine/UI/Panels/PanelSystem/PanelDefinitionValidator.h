#pragma once
#include <optional>
#include "../../Core/UIErrors.h"
#include "../../Core/UIResults.h"
#include "PanelDefinitions.h"

class PanelDefinitionValidator final
{
public:
    [[nodiscard]] static UIResult<void> Validate(const PanelDefinition& definition);
    [[nodiscard]] static std::optional<UIError> ValidateDetailed(const PanelDefinition& definition);
};
