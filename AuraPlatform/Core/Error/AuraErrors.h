#pragma once
#include <stdexcept>

enum class AuraErrorCode
{
    None,
    InvalidError,
    DomainError,
    InvalidIdentity,
    DuplicateRegistration,
    NotFound,
    Unauthorized
};
class AuraError final
{
public:
    explicit AuraError(AuraErrorCode errorCode)
        :errorCode(errorCode)
    {
        if (errorCode == AuraErrorCode::None)
        {
            throw std::invalid_argument("AuraError cannot be constructed with AuraErrorCode::None");
        }
    }
    
    
    [[nodiscard]] AuraErrorCode GetErrorCode() const noexcept
    {
        return errorCode;
    }

private:
    AuraErrorCode errorCode;
};
