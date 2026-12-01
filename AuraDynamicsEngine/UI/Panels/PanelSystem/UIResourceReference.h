#pragma once
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"
#include "../../Core/UITypes.h"

struct UIResourceReference
{
    AuraID resourceID;
    bool useSubRect = false;
    UIRect sourceRect{};
};
