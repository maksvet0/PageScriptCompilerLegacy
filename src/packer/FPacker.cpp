#include "FPacker.hpp"

#define BYTE(x) static_cast<unsigned char>(x)

namespace ps::Compiler::packer {
    void addLongToVectorLE(std::vector<unsigned char>& target, long long value) {
        target.push_back(BYTE(value & 0xFF));
        target.push_back(BYTE((value >> 8) & 0xFF));
        target.push_back(BYTE((value >> 16) & 0xFF));
        target.push_back(BYTE((value >> 24) & 0xFF));
        target.push_back(BYTE((value >> 32) & 0xFF));
        target.push_back(BYTE((value >> 40) & 0xFF));
        target.push_back(BYTE((value >> 48) & 0xFF));
        target.push_back(BYTE((value >> 56) & 0xFF));
    }

    void addStringToVector(std::vector<unsigned char>& target, std::string value) {
        target.insert(target.end(), value.begin(), value.end());
        target.push_back(0x00);
    }

    std::vector<unsigned char> pack(const DInfo &info) {
        std::vector<unsigned char> result;
        result.reserve(20 + info.package_name.size() + 1);
        _::packHeader(result, info);
        _::packCode(result, info.code);
        result.push_back(0xFF);
        result.insert(result.end(), 7, 0);

        return result;
    }

    void _::packHeader(std::vector<unsigned char> &target, const DInfo &info) {
        target = { 0x50, 0x58, 0x46, 0x32, 0x00, 0x00, 0x00, 0x00 };

        target.push_back(info.package_type);
        target.push_back(info.system_architecture);
        target.push_back(info.system_os);
        target.insert(target.end(), info.package_version.begin(), info.package_version.end());
        target.insert(target.end(), 2, 0); // 8 byte

        addLongToVectorLE(target, info.package_signature); // 8 byte

        addStringToVector(target, info.package_name);

        const unsigned char REAL_HEADER_SIZE = target.size();
        const unsigned char ALIGNMENT = ((REAL_HEADER_SIZE + 7) & ~7) - REAL_HEADER_SIZE;
        target.insert(target.end(), ALIGNMENT, 0);
    }

    void _::packCode(std::vector<unsigned char>& target, const std::vector<unsigned char>& data) {
        target.push_back(0x01);
        target.insert(target.end(), 7, 0); // 8 bytes

        addLongToVectorLE(target, static_cast<long long>(data.size())); // 8 bytes

        target.insert(target.end(), data.begin(), data.end()); // content

        const unsigned char ALIGNMENT = ((data.size() + 7) & ~7) - data.size();
        target.insert(target.end(), ALIGNMENT, 0);
    }
}
