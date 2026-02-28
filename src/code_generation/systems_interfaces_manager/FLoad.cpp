#include "FLoad.hpp"
#include <boost/dll/shared_library.hpp>
#include "ASystemInterface.hpp"

namespace ps::Compiler::code_generation::systems_interfaces_manager {
    SystemInterface::Self load(const std::string &path, const std::string& encoder_name) {
        boost::dll::shared_library lib(path);
        lib.get<SystemInterface::InitFunction>("init")(encoder_name);

        return SystemInterface::Self {
            .info = lib.get<SystemInterface::InfoFunction>("info")(),
            .exit = lib.get<SystemInterface::ExitFunction>("exit"),
            .returnRegister = lib.get<SystemInterface::ReturnRegisterFunction>("returnRegister")
        };
    }
}
