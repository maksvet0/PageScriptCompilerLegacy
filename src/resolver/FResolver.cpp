#include "FResolver.hpp"

#include <complex>

#include "src/frontend/FToString.hpp"
#include "src/utils/Resolver.hpp"

namespace ps::Compiler::resolver {
    std::vector<errors::DError> resolve(const _PR_NODES& nodes) {
        std::vector<errors::DError> result;

        auto ctx = DContext {
            .parent = std::nullopt,
            .type_of_instruction = std::nullopt,
            .variables = {},
            .consts = {},
        };

        for (const auto& node : nodes) {
            const auto errors = _::resolveUnknown(node, ctx);
            if (!errors.empty())
                result.insert(result.end(), errors.begin(), errors.end());
        }

        return result;
    }

    std::vector<errors::DError> _::resolveUnknown(
        parser::nodes::ANode node,
        DContext& ctx
    ) {
        std::vector<errors::DError> result;

        switch (node.index()) {
            case parser::nodes::indicators::FUNCTION_DEFINE: {
                const auto def = std::get<parser::nodes::DFunctionDefine>(node);

                ctx.parent = def.name;
                ctx.type_of_instruction = def.return_type;
                auto ctx2 = utils::deepCopy(ctx);

                if (const auto err = resolveFunctionDefine(def, ctx2); !err.empty())
                    result.insert(result.end(), err.begin(), err.end());

                ctx.parent = std::nullopt;
                break;
            }
            case parser::nodes::indicators::BINARY_OPERATION: {
                const auto op = std::get<parser::nodes::DBinaryOperation>(node);

                const auto err1 = resolveUnknown(*op.first, ctx);
                if (!err1.empty())
                    result.insert(result.end(), err1.begin(), err1.end());

                const auto err2 = resolveUnknown(*op.second, ctx);
                if (!err2.empty())
                    result.insert(result.end(), err2.begin(), err2.end());

                break;
            }
            case parser::nodes::indicators::STRING: {
                const auto str = std::get<parser::nodes::DString>(node);
                if (str.type == parser::nodes::DString::EType::IDENTIFIER) {
                    const auto err = resolveIdentifier(str.data, ctx);
                    if (err.has_value())
                        result.push_back(err.value());
                }
                break;
            }
            default: break;
        }


        return result;
    }

    std::vector<errors::DError> _::resolveFunctionDefine(const parser::nodes::DFunctionDefine& node, DContext &context) {
        std::vector<errors::DError> result;

        for (const auto& [name, type, default_value] : node.arguments) {
            if (default_value) {
                if (auto err = resolveUnknown(*default_value, context); !err.empty())
                    result.insert(result.end(), err.begin(), err.end());
            }
            context.consts.push_back(
                {
                    .name = name,
                    .type = type
                }
            );
        }

        for (const auto& ch : node.children) {
            if (const auto err = resolveUnknown(ch, context); !err.empty())
                result.insert(result.end(), err.begin(), err.end());
        }

        return result;
    }

    std::optional<errors::DError> _::resolveIdentifier(const std::string &target, const DContext &context) {
        const auto found = check::found(target, context);
        if (std::holds_alternative<errors::DError>(found))
            return std::get<errors::DError>(found);

        const auto err = check::type(
            target,
            std::get<parser::nodes::types::AType>(found),
            context
        );
        if (err.has_value())
            return err.value();

        return std::nullopt;
    }

    std::optional<errors::DError> _::check::type(
            const std::string& target,
            parser::nodes::types::AType type_of_target,
            const DContext& context
        ) {

        if (context.type_of_instruction.has_value())
            if (type_of_target == context.type_of_instruction)
                return std::nullopt;

        return errors::DError {
            .type = errors::EErrorType::TYPE_NOT_MATCHES,
            .in_function = context.parent.value_or("null"),
            .info = errors::DTypeNotMatchesErrorInfo {
                .target = target,
                .current_type = frontend::toString(context.type_of_instruction.value()),
                .type_needed = frontend::toString(type_of_target)
            }
        };
    }

    std::variant<parser::nodes::types::AType, errors::DError> _::check::found(const std::string& target, const DContext &context) {
        for (const auto& [name, type] : context.consts) {
            if (name == target)
                return type;
        }
        for (const auto& [name, type] : context.variables) {
            if (name == target)
                return type;
        }

        return errors::DError {
            .type = errors::EErrorType::NOT_FOUND_IN_FIELD_OF_VIEW,
            .in_function = context.parent.value_or("null"),
            .info = errors::DNotFoundInFieldOfViewErrorInfo {
                .target = target
            }
        };
    }
}
