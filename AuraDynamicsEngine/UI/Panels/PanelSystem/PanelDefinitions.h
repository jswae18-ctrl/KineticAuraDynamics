#pragma once
#include <string>
#include <vector>
#include "../../../../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"
#include "../../../../AuraPlatform/Versioning/AuraSchemaVersion.h"
#include "../../Core/UITypes.h"
#include "UIElementDefinitions.h"
#include "UIStyleDefinitions.h"

struct PanelBehaviorFlags
{
    bool draggable = true;
    bool resizable = false;
    bool closable = true;
    bool minimizable = true;
    bool startVisible = true;
};

struct PanelDefinition
{
    AuraID panelID;
    AuraSchemaVersion schemaVersion{};
    std::string title;

    UIRect bounds{};
    UISize minSize{};
    UISize maxSize{};

    PanelBehaviorFlags behavior{};
    UIStyleDefinition style{};

    std::vector<UIElementDefinition> elements;
};
