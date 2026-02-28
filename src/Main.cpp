#include <fstream>
#include <iostream>
#include <sstream>
#include <boost/filesystem.hpp>

#include "code_generation/Generator.hpp"
#include "code_generation/systems_interfaces_manager/FLoad.hpp"
#include "encoders_manager/FLoad.hpp"
#include "lexer/FRouter.hpp"
#include "packer/FPacker.hpp"
#include "parser/FRouter.hpp"
#include "resolver/FResolver.hpp"

#define RED "\033[91m"
#define YELLOW "\033[93m"
#define GREEN "\033[92m"
#define BLUE "\033[36m"
#define INDIGO "\033[94m"
#define VIOLET "\033[95m"
#define RESET "\033[0m"

const static std::string LOGO = R"( _____                                                                                       _____
( ___ )                                                                                     ( ___ )
 |   |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|   |
 |   |      '||'''|,                          .|'''|                              ||         |   |
 |   |       ||   ||                          ||                    ''            ||         |   |
 |   |       ||...|'  '''|.  .|''|, .|''|,    `|'''|, .|'', '||''|  ||  '||''|, ''||''       |   |
 |   |       ||      .|''||  ||  || ||..||     .   || ||     ||     ||   ||  ||   ||         |   |
 |   |      .||      `|..||. `|..|| `|...      |...|' `|..' .||.   .||.  ||..|'   `|..'      |   |
 |   |                           ||                                      ||                  |   |
 |   |                        `..|'                                     .||                  |   |
 |___|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|___|
(_____)                                                                                     (_____)
)";

const static std::string ROOT_OF_ENCODERS = "res/encoders/";
const static std::string ROOT_OF_SYSTEM_INTERFACES = "res/systems_interfaces/";

std::string readFile(std::string path) {
    boost::filesystem::path p(path);
    std::ifstream file(p.string().c_str());
    std::stringstream buffer;

    if (file.is_open()) {
        buffer << file.rdbuf();
    } else {
        throw std::runtime_error("Не удалось отрыть файл");
    }

    return buffer.str();
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Недостаточно аргументов\nПАМЯТКА: PSCL можно использовать через `pscl <имя файла> <файл системного интерфейса> <файл кодировщика архитектуры>";
        return 1;
    }
    const auto file_path = argv[1];
    const auto txt = readFile(file_path);
    const auto lex = ps::Compiler::lexer::tokenize(txt);
    const auto prs = ps::Compiler::parser::parse(lex);
    const auto err = ps::Compiler::resolver::resolve(prs);
    const auto enc = ps::Compiler::encoders_manager::load(ROOT_OF_ENCODERS + argv[3]);
    const auto sit = ps::Compiler::code_generation::systems_interfaces_manager::load(ROOT_OF_SYSTEM_INTERFACES + argv[2], enc.info.name);
    const auto gen = ps::Compiler::code_generation::Generator(prs, sit).generate();
    const auto cod = ps::Compiler::encoders_manager::encode(enc, gen);
    const auto pkd = ps::Compiler::packer::pack(
        ps::Compiler::packer::DInfo {
            .code = cod,
            .package_type = 0x01,
            .package_version = { 0, 0, 1 },
            .system_architecture = enc.info.id,
            .system_os = sit.info.id,
            .package_signature = 0,
            .package_name = "ps.Example"
        }
    );
    std::ofstream outfile("out.pxf", std::ios::out | std::ios::binary);
    if (outfile.is_open()) {
        outfile.write(reinterpret_cast<const char*>(pkd.data()), pkd.size());
        outfile.close();
    }
    std::cout << BLUE << LOGO << RESET << std::endl;
    if (!err.empty()) {
        std::cout << "[ИНФО] Файл" << VIOLET << " \'" << file_path << '\'' << RESET << " НЕ скомпилировался!" << std::endl;
        std::cout << "[INFO] " << RED << "Errors: " << err.size() << RESET << " | " << YELLOW << "Warnings: " << 0 << std::endl;
        std::cout << RED << "[ERROR] Errors list:\n";
        unsigned int i = 0;
        for (auto er : err) {
            i++;
            std::cout << '\t' << i << ". Ошибка компиляции в '" << file_path << "':\n";
            switch (er.type) {
                case ps::Compiler::resolver::errors::EErrorType::NOT_FOUND_IN_FIELD_OF_VIEW: {
                    auto info = std::get<ps::Compiler::resolver::errors::DNotFoundInFieldOfViewErrorInfo>(er.info);
                    std::cout << "\t\t'" << info.target << "' не найден в текущей области видимости (глобальная + в функции'" << er.in_function << "'\n";
                    break;
                }
                case ps::Compiler::resolver::errors::EErrorType::TYPE_NOT_MATCHES: {
                    auto info = std::get<ps::Compiler::resolver::errors::DTypeNotMatchesErrorInfo>(er.info);
                    std::cout << "\t\t'" << info.target << "' не совпадает с типом '" << info.type_needed << "' который нужен в этой конструкции.\n";
                    std::cout << "\t\tВместо типа '" << info.target << "' использовался '" << info.current_type << "'\n";
                    std::cout << "\t\tОшибка была в функции '" << er.in_function << "'.\n";
                    break;
                }
            }
        }
        std::cout << "[ОШИБКА] ОШИБКА! (по вине пользователя) ПРЕКРАЩАЕМ КОМПИЛЯЦИЮ!" << RESET << std::endl;
        return 3;
    }

    std::cout << "[ИНФО] Файл" << VIOLET << " \'" << file_path << '\'' << RESET << " скомпилировался!" << std::endl;
    std::cout << "[ИНФО] " << RED << "Ошибки: " << err.size() << RESET << " | " << YELLOW << "Предупреждения: " << 0 << std::endl;


    return 0;
}
