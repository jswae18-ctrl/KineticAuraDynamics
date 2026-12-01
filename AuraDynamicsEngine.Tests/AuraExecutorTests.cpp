#include <gtest/gtest.h>
#include "../AuraPlatform/AuraIDS/CoreIDS/AuraID.h"
#include "../AuraPlatform/Security/Capabilities/AuraCapability.h"
#include "../AuraPlatform/Security/Authorization/AuraPermissionPolicy.h"
#include "../AuraPlatform/Commands/AuraCommandDefinition.h"
#include "../AuraPlatform/Commands/AuraCommandContext.h"
#include "../AuraPlatform/Commands/AuraCommandRegistry.h"
#include "../AuraPlatform/Commands/AuraCommandDispatcher.h"
#include "../AuraPlatform/Commands/Execution/AuraCommandHandler.h"
#include "../AuraPlatform/Commands/Execution/AuraCommandHandlerREG.h"
#include "../AuraPlatform/Commands/Execution/AuraCommandExecutor.h"

// TEST 25: Handler registration
TEST(AuraCommandExecutorTests, RegistersValidHandlerAndRejectsDuplicatesOrEmpty)
{
    AuraCommandHandlerREG handlerRegistry;
    const AuraID commandID("Render.ClearScreen");

    const auto firstRegister = handlerRegistry.RegisterHandler(
        commandID,
        [](const AuraCommandContext&) -> AuraResult<void>
        {
            return AuraResult<void>{};
        });

    EXPECT_TRUE(firstRegister.Succeeded());
    EXPECT_TRUE(handlerRegistry.HasHandler(commandID));
    EXPECT_NE(handlerRegistry.FindHandler(commandID), nullptr);

    // Duplicate ID must fail with DuplicateRegistration
    const auto duplicateRegister = handlerRegistry.RegisterHandler(
        commandID,
        [](const AuraCommandContext&) -> AuraResult<void>
        {
            return AuraResult<void>{};
        });

    EXPECT_FALSE(duplicateRegister.Succeeded());
    EXPECT_EQ(duplicateRegister.GetError().GetErrorCode(), AuraErrorCode::DuplicateRegistration);

    // Empty callable must fail with InvalidError
    const auto emptyHandlerRegister = handlerRegistry.RegisterHandler(
        AuraID("Render.Resize"),
        HandlerExecution::AuraCommandHandler{});

    EXPECT_FALSE(emptyHandlerRegister.Succeeded());
    EXPECT_EQ(emptyHandlerRegister.GetError().GetErrorCode(), AuraErrorCode::InvalidError);
}

// TEST 26: Missing handler
TEST(AuraCommandExecutorTests, FailsWithNotFoundWhenAuthorizedCommandHasNoHandler)
{
    AuraCommandRegistry commandRegistry;
    AuraPermissionPolicy permissionPolicy;
    AuraCommandHandlerREG handlerRegistry;

    const AuraID commandID("System.Shutdown");
    const AuraID requesterID("Admin.User");
    const AuraCapability requiredCap(AuraID("Cap.SystemAdmin"));

    ASSERT_TRUE(commandRegistry.RegisterAuraCommand(AuraCommandDefinition(commandID, requiredCap)).Succeeded());
    ASSERT_TRUE(permissionPolicy.GrantCapability(requesterID, requiredCap).Succeeded());

    const AuraCommandDispatcher dispatcher(commandRegistry, permissionPolicy);
    const AuraCommandExecutor executor(dispatcher, handlerRegistry);
    const AuraCommandContext context(requesterID);

    const AuraResult<void> result = executor.ExecuteCommand(commandID, context);

    EXPECT_FALSE(result.Succeeded());
    EXPECT_EQ(result.GetError().GetErrorCode(), AuraErrorCode::NotFound);
}

// TEST 27: Authorized execution
TEST(AuraCommandExecutorTests, ExecutesRegisteredHandlerWhenAuthorized)
{
    AuraCommandRegistry commandRegistry;
    AuraPermissionPolicy permissionPolicy;
    AuraCommandHandlerREG handlerRegistry;

    const AuraID commandID("Camera.Reset");
    const AuraID requesterID("Engine.Input");
    const AuraCapability requiredCap(AuraID("Cap.CameraControl"));

    ASSERT_TRUE(commandRegistry.RegisterAuraCommand(AuraCommandDefinition(commandID, requiredCap)).Succeeded());
    ASSERT_TRUE(permissionPolicy.GrantCapability(requesterID, requiredCap).Succeeded());

    bool handlerWasInvoked = false;
    ASSERT_TRUE(handlerRegistry.RegisterHandler(
        commandID,
        [&handlerWasInvoked](const AuraCommandContext&) -> AuraResult<void>
        {
            handlerWasInvoked = true;
            return AuraResult<void>{};
        }).Succeeded());

    const AuraCommandDispatcher dispatcher(commandRegistry, permissionPolicy);
    const AuraCommandExecutor executor(dispatcher, handlerRegistry);
    const AuraCommandContext context(requesterID);

    const AuraResult<void> result = executor.ExecuteCommand(commandID, context);

    EXPECT_TRUE(result.Succeeded());
    EXPECT_TRUE(handlerWasInvoked);
}

// TEST 28: Unauthorized request never invokes handler
TEST(AuraCommandExecutorTests, UnauthorizedRequestNeverInvokesHandler)
{
    AuraCommandRegistry commandRegistry;
    AuraPermissionPolicy permissionPolicy;
    AuraCommandHandlerREG handlerRegistry;

    const AuraID commandID("Debug.WipeState");
    const AuraID unauthorizedRequester("Guest.User");
    const AuraCapability requiredCap(AuraID("Cap.DebugRoot"));

    ASSERT_TRUE(commandRegistry.RegisterAuraCommand(AuraCommandDefinition(commandID, requiredCap)).Succeeded());

    bool handlerWasInvoked = false;
    ASSERT_TRUE(handlerRegistry.RegisterHandler(
        commandID,
        [&handlerWasInvoked](const AuraCommandContext&) -> AuraResult<void>
        {
            handlerWasInvoked = true;
            return AuraResult<void>{};
        }).Succeeded());

    const AuraCommandDispatcher dispatcher(commandRegistry, permissionPolicy);
    const AuraCommandExecutor executor(dispatcher, handlerRegistry);
    const AuraCommandContext context(unauthorizedRequester);

    const AuraResult<void> result = executor.ExecuteCommand(commandID, context);

    EXPECT_FALSE(result.Succeeded());
    EXPECT_EQ(result.GetError().GetErrorCode(), AuraErrorCode::Unauthorized);
    EXPECT_FALSE(handlerWasInvoked);
}

// TEST 29: Handler failure propagation
TEST(AuraCommandExecutorTests, PropagatesDomainErrorReturnedByHandler)
{
    AuraCommandRegistry commandRegistry;
    AuraPermissionPolicy permissionPolicy;
    AuraCommandHandlerREG handlerRegistry;

    const AuraID commandID("Device.Connect");
    const AuraID requesterID("System.Service");
    const AuraCapability requiredCap(AuraID("Cap.DeviceIO"));

    ASSERT_TRUE(commandRegistry.RegisterAuraCommand(AuraCommandDefinition(commandID, requiredCap)).Succeeded());
    ASSERT_TRUE(permissionPolicy.GrantCapability(requesterID, requiredCap).Succeeded());

    ASSERT_TRUE(handlerRegistry.RegisterHandler(
        commandID,
        [](const AuraCommandContext&) -> AuraResult<void>
        {
            return AuraResult<void>(AuraError(AuraErrorCode::DomainError));
        }).Succeeded());

    const AuraCommandDispatcher dispatcher(commandRegistry, permissionPolicy);
    const AuraCommandExecutor executor(dispatcher, handlerRegistry);
    const AuraCommandContext context(requesterID);

    const AuraResult<void> result = executor.ExecuteCommand(commandID, context);

    EXPECT_FALSE(result.Succeeded());
    EXPECT_EQ(result.GetError().GetErrorCode(), AuraErrorCode::DomainError);
}
