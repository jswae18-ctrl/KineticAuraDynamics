#include <gtest/gtest.h>
#include "../AuraDynamicsEngine/UI/Panels/PanelSystem/PanelDefinitions.h"
#include "../AuraDynamicsEngine/UI/Panels/PanelSystem/PanelDefinitionValidator.h"

namespace
{
    PanelDefinition MakeValidPanel()
    {
        PanelDefinition panel;
        panel.panelID = AuraID("Panel.TacticalHUD");
        panel.title = "Tactical HUD";
        panel.bounds = { { 100.0f, 100.0f }, { 400.0f, 300.0f } };

        UIElementDefinition container;
        container.elementID = AuraID("Element.HeaderContainer");
        container.type = UIElementType::Container;
        container.bounds = { { 0.0f, 0.0f }, { 400.0f, 40.0f } };

        UIElementDefinition closeButton;
        closeButton.elementID = AuraID("Element.CloseButton");
        closeButton.parentID = AuraID("Element.HeaderContainer");
        closeButton.type = UIElementType::Button;
        closeButton.bounds = { { 360.0f, 5.0f }, { 30.0f, 30.0f } };
        closeButton.text = "X";
        closeButton.localAction = UIActionDefinition{ UIActionType::ClosePanel, AuraID{}, panel.panelID };

        panel.elements.push_back(container);
        panel.elements.push_back(closeButton);
        return panel;
    }
}

// TEST 38: Default definition
TEST(PanelDefinitionValidatorTests, RejectsDefaultConstructedDefinition)
{
    const PanelDefinition defaultPanel{};

    const auto result = PanelDefinitionValidator::Validate(defaultPanel);
    const auto detailed = PanelDefinitionValidator::ValidateDetailed(defaultPanel);

    EXPECT_FALSE(result.Succeeded());
    ASSERT_TRUE(detailed.has_value());
    EXPECT_EQ(detailed->GetUIError(), UIErrors::InvalidID);
}

// TEST 39: Valid definition
TEST(PanelDefinitionValidatorTests, AcceptsCompleteValidPanelDefinition)
{
    const PanelDefinition validPanel = MakeValidPanel();

    const auto result = PanelDefinitionValidator::Validate(validPanel);
    const auto detailed = PanelDefinitionValidator::ValidateDetailed(validPanel);

    EXPECT_TRUE(result.Succeeded());
    EXPECT_FALSE(detailed.has_value());
}

// TEST 40: Invalid identity
TEST(PanelDefinitionValidatorTests, RejectsEmptyPanelOrElementIdentity)
{
    PanelDefinition emptyPanelID = MakeValidPanel();
    emptyPanelID.panelID = AuraID{};

    const auto panelDetailed = PanelDefinitionValidator::ValidateDetailed(emptyPanelID);
    ASSERT_TRUE(panelDetailed.has_value());
    EXPECT_EQ(panelDetailed->GetUIError(), UIErrors::InvalidID);

    PanelDefinition emptyElementID = MakeValidPanel();
    emptyElementID.elements[0].elementID = AuraID{};

    const auto elementDetailed = PanelDefinitionValidator::ValidateDetailed(emptyElementID);
    ASSERT_TRUE(elementDetailed.has_value());
    EXPECT_EQ(elementDetailed->GetUIError(), UIErrors::InvalidID);
}

// TEST 41: Duplicate identity
TEST(PanelDefinitionValidatorTests, RejectsDuplicateElementIDsOrElementMatchingPanelID)
{
    PanelDefinition duplicateElements = MakeValidPanel();
    duplicateElements.elements[1].elementID = duplicateElements.elements[0].elementID;

    const auto dupDetailed = PanelDefinitionValidator::ValidateDetailed(duplicateElements);
    ASSERT_TRUE(dupDetailed.has_value());
    EXPECT_EQ(dupDetailed->GetUIError(), UIErrors::DuplicateID);

    PanelDefinition matchesPanelID = MakeValidPanel();
    matchesPanelID.elements[0].elementID = matchesPanelID.panelID;

    const auto panelMatchDetailed = PanelDefinitionValidator::ValidateDetailed(matchesPanelID);
    ASSERT_TRUE(panelMatchDetailed.has_value());
    EXPECT_EQ(panelMatchDetailed->GetUIError(), UIErrors::DuplicateID);
}

// TEST 42: Invalid geometry
TEST(PanelDefinitionValidatorTests, RejectsZeroOrNegativeSizesAndInvertedConstraints)
{
    PanelDefinition zeroPanelWidth = MakeValidPanel();
    zeroPanelWidth.bounds.size.width = 0.0f;

    const auto zeroDetailed = PanelDefinitionValidator::ValidateDetailed(zeroPanelWidth);
    ASSERT_TRUE(zeroDetailed.has_value());
    EXPECT_EQ(zeroDetailed->GetUIError(), UIErrors::InvalidProperty);

    PanelDefinition invertedBounds = MakeValidPanel();
    invertedBounds.minSize = { 300.0f, 200.0f };
    invertedBounds.maxSize = { 150.0f, 400.0f };

    const auto constraintDetailed = PanelDefinitionValidator::ValidateDetailed(invertedBounds);
    ASSERT_TRUE(constraintDetailed.has_value());
    EXPECT_EQ(constraintDetailed->GetUIError(), UIErrors::InvalidProperty);

    PanelDefinition negativeElement = MakeValidPanel();
    negativeElement.elements[0].bounds.size.height = -10.0f;

    const auto elemGeoDetailed = PanelDefinitionValidator::ValidateDetailed(negativeElement);
    ASSERT_TRUE(elemGeoDetailed.has_value());
    EXPECT_EQ(elemGeoDetailed->GetUIError(), UIErrors::InvalidProperty);
}

// TEST 43: Broken hierarchy
TEST(PanelDefinitionValidatorTests, RejectsElementReferencingMissingParent)
{
    PanelDefinition brokenParent = MakeValidPanel();
    brokenParent.elements[1].parentID = AuraID("Element.DoesNotExist");

    const auto detailed = PanelDefinitionValidator::ValidateDetailed(brokenParent);
    ASSERT_TRUE(detailed.has_value());
    EXPECT_EQ(detailed->GetUIError(), UIErrors::NotFound);
}

// TEST 44: Cyclic hierarchy
TEST(PanelDefinitionValidatorTests, RejectsSelfParentAndMultiNodeCycles)
{
    PanelDefinition selfCycle = MakeValidPanel();
    selfCycle.elements[0].parentID = selfCycle.elements[0].elementID;

    const auto selfDetailed = PanelDefinitionValidator::ValidateDetailed(selfCycle);
    ASSERT_TRUE(selfDetailed.has_value());
    EXPECT_EQ(selfDetailed->GetUIError(), UIErrors::ValidationFailed);

    PanelDefinition twoNodeCycle = MakeValidPanel();
    twoNodeCycle.elements[0].parentID = twoNodeCycle.elements[1].elementID;
    twoNodeCycle.elements[1].parentID = twoNodeCycle.elements[0].elementID;

    const auto cycleDetailed = PanelDefinitionValidator::ValidateDetailed(twoNodeCycle);
    ASSERT_TRUE(cycleDetailed.has_value());
    EXPECT_EQ(cycleDetailed->GetUIError(), UIErrors::ValidationFailed);
}

// TEST 45: Missing reference
TEST(PanelDefinitionValidatorTests, RejectsImageWithMissingResourceOrIncompleteBinding)
{
    PanelDefinition missingImageRef = MakeValidPanel();
    UIElementDefinition badImage;
    badImage.elementID = AuraID("Element.RadarIcon");
    badImage.type = UIElementType::Image;
    badImage.bounds = { { 10.0f, 50.0f }, { 64.0f, 64.0f } };
    missingImageRef.elements.push_back(badImage);

    const auto imgDetailed = PanelDefinitionValidator::ValidateDetailed(missingImageRef);
    ASSERT_TRUE(imgDetailed.has_value());
    EXPECT_EQ(imgDetailed->GetUIError(), UIErrors::InvalidDefinition);

    PanelDefinition missingBindingRef = MakeValidPanel();
    missingBindingRef.elements[0].bindings.push_back(
        UIBindingDefinition{ AuraID{}, UIBindTargetProperty::Text, "N/A" });

    const auto bindDetailed = PanelDefinitionValidator::ValidateDetailed(missingBindingRef);
    ASSERT_TRUE(bindDetailed.has_value());
    EXPECT_EQ(bindDetailed->GetUIError(), UIErrors::InvalidDefinition);
}
