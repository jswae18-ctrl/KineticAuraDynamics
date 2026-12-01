#pragma once
#include <cstdint>
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"
#include "../../Core/UITypes.h"

struct UIColorRGBA
{
    float r = 1.0f;
    float g = 1.0f;
    float b = 1.0f;
    float a = 1.0f;
};

struct UIStyleDefinition
{
    AuraID styleID;
    UIMargin padding{};
    float borderThickness = 1.0f;
    UIColorRGBA backgroundColor{ 0.1f, 0.1f, 0.12f, 0.95f };
    UIColorRGBA borderColor{ 0.3f, 0.35f, 0.4f, 1.0f };
    UIColorRGBA textColor{ 1.0f, 1.0f, 1.0f, 1.0f };
};
