#pragma once

#include "ASystemInterface.hpp"

namespace ps::Compiler::code_generation::systems_interfaces_manager {
    SystemInterface::Self load(const std::string &path, const std::string& encoder_name);
}
