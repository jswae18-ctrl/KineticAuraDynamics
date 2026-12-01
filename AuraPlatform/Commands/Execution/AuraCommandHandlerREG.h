#pragma once
#include <unordered_map>
#include "AuraCommandHandler.h"
#include "../../AuraIDS/CoreIDS/AuraHasher.h"
#include "../../AuraIDS/CoreIDS/AuraID.h"
#include "../../Core/Result/AuraResults.h"

// THE OFFICIAL AURA COMMAND HANDLER REGISTRY
class AuraCommandHandlerREG
{
public:
    AuraCommandHandlerREG() = default;

    AuraResult<void> RegisterHandler(const AuraID& commandID, HandlerExecution::AuraCommandHandler commandHandler);

    [[nodiscard]] bool HasHandler(const AuraID& commandID) const;
    [[nodiscard]] const HandlerExecution::AuraCommandHandler* FindHandler(const AuraID& commandID) const;

private:
    std::unordered_map<AuraID, HandlerExecution::AuraCommandHandler, AuraHasher> handlerRegistry;
};
