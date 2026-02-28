#pragma once

#include <array>
#include <string>
#include <vector>

namespace ps::Compiler::packer {
    struct DInfo final {
        std::vector<unsigned char> code;
        std::vector<unsigned char> data;
        unsigned char package_type;
        std::array<unsigned char, 3> package_version;
        unsigned char system_architecture;
        unsigned char system_os;
        long long package_signature;
        std::string package_name;
    };
    std::vector<unsigned char> pack(const DInfo &info);
    namespace _ {
        void packHeader(std::vector<unsigned char>& target, const DInfo &info);
        void packCode(std::vector<unsigned char>& target, const std::vector<unsigned char>& data);
    }
}
