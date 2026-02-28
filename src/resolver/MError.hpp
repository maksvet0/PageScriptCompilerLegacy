#pragma once

#include <string>

#include "src/parser/nodes/DMNodes.hpp"

namespace ps::Compiler::resolver::errors {
    enum class EErrorType {
        NOT_FOUND_IN_FIELD_OF_VIEW,
        TYPE_NOT_MATCHES,
    };

    struct DNotFoundInFieldOfViewErrorInfo {
        std::string target;
    };
    struct DTypeNotMatchesErrorInfo {
        std::string target;
        std::string current_type;
        std::string type_needed;
    };

    struct DError final {
        EErrorType type;
        std::string in_function;
        std::variant<
            DNotFoundInFieldOfViewErrorInfo,
            DTypeNotMatchesErrorInfo
        > info;
    };
}
