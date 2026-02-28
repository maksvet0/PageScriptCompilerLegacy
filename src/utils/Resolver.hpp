#pragma once

#include <memory>
#include <vector>
#include "src/resolver/DMData.h"

namespace ps::Compiler::resolver::utils {
    inline DContext deepCopy(DContext target) {
        std::vector<entities::DA> variables;
        variables.insert(variables.end(), target.variables.begin(), target.variables.end());
        std::vector<entities::DA> consts;
        consts.insert(consts.end(), target.consts.begin(), target.consts.end());

        return DContext {
            .parent = target.parent,
            .type_of_instruction = target.type_of_instruction,
            .variables = variables,
            .consts = consts
        };
    }
}
