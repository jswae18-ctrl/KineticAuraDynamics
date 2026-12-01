#pragma once
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"


enum class UIActionType
{
    None,
    SelectElement,
    MinimizePanel,
    RestorePanel,
    ClosePanel,
    ChangePage,
    Custom
};

struct UIActionDefinition
{
    UIActionType type = UIActionType::None;
    AuraID actionID;
    AuraID targetID;
};
