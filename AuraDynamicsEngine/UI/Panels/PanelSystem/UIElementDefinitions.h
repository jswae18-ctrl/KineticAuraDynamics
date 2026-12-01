#pragma once
#include <optional>
#include <string>
#include <vector>
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"
#include "../../Core/UITypes.h"
#include "UIActionDefinitions.h"
#include "UIBindingDefinitions.h"
#include "UIResourceReference.h"
#include "UIStyleDefinitions.h"

enum class UIElementType
{
    None,
    Container,
    Button,
    Text,
    Image
};

struct UIElementDefinition
{
    AuraID elementID;
    AuraID parentID;
    UIElementType type = UIElementType::None;

    UIRect bounds{};
    bool visible = true;
    bool enabled = true;

    UIStyleDefinition style{};
    std::vector<UIBindingDefinition> bindings;

    std::optional<UIActionDefinition> localAction;
    AuraID commandID;

    std::string text;
    UIResourceReference resource{};
};
