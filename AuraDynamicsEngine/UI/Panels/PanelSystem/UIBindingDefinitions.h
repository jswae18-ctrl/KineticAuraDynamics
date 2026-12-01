#pragma once
#include <string>
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"

enum class UIBindTargetProperty
{
    None,
    Text,
    Value,
    Visibility,
    Color
};

struct UIBindingDefinition
{
    AuraID sourceBindingID;
    UIBindTargetProperty targetProperty = UIBindTargetProperty::None;
    std::string fallbackText;
};
