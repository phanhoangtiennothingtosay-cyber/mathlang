#include "mathlang/runtime.hpp"
#include <boost/multiprecision/cpp_dec_float.hpp>
#include <cctype>
#include <iomanip>
#include <ostream>
#include <string>
#include <utility>
#include <vector>
namespace mathlang {
namespace {
std::string lower(std::string value) {
    for (char& c : value) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return value;
}
void write_value(std::ostream& out, const RuntimeValue& value) {
    if (value.type == RuntimeValue::Type::Number) out << std::setprecision(100) << std::defaultfloat << value.number << '\n';
    else if (value.type == RuntimeValue::Type::Boolean) out << (value.boolean ? "true" : "false") << '\n';
}
RuntimeResult completed() {
    RuntimeResult result; result.valid = true; result.value.type = RuntimeValue::Type::Undefined; return result;
}
}
RuntimeResult Runtime::evaluate(const Expression& expression) const { return evaluate_expression(expression); }
RuntimeResult Runtime::execute(const Program& program, std::ostream& output) {
    for (const auto& statement : program.statements) {
        if (const auto* item = dynamic_cast<const AssignmentStatement*>(statement.get())) {
            const auto result = evaluate(*item->value);
            if (!result.valid) return result;
            if (result.value.type != RuntimeValue::Type::Number) return error("Variable assignments currently require numeric values.");
            if (!variables_.define_or_set(item->target, result.value.number)) return error("Invalid variable name in assignment.");
            continue;
        }
        if (const auto* item = dynamic_cast<const PrintStatement*>(statement.get())) {
            const auto result = evaluate(*item->value);
            if (!result.valid) return result;
            write_value(output, result.value);
            continue;
        }
        if (const auto* item = dynamic_cast<const ExpressionStatement*>(statement.get())) {
            const auto result = evaluate(*item->expression);
            if (!result.valid) return result;
            write_value(output, result.value);
            continue;
        }
        return error("Program contains an unsupported statement.");
    }
    return completed();
}
RuntimeResult Runtime::evaluate_expression(const Expression& expression) const {
    if (const auto* n = dynamic_cast<const NumberExpression*>(&expression)) return evaluate_number(*n);
    if (const auto* n = dynamic_cast<const IdentifierExpression*>(&expression)) return evaluate_identifier(*n);
    if (const auto* n = dynamic_cast<const UnaryExpression*>(&expression)) return evaluate_unary(*n);
    if (const auto* n = dynamic_cast<const BinaryExpression*>(&expression)) return evaluate_binary(*n);
    if (const auto* n = dynamic_cast<const FactorialExpression*>(&expression)) return evaluate_factorial(*n);
    if (const auto* n = dynamic_cast<const CallExpression*>(&expression)) return evaluate_call(*n);
    return error("Expression cannot be evaluated.");
}
RuntimeResult Runtime::evaluate_number(const NumberExpression& e) const {
    if (!boost::multiprecision::isfinite(e.value)) return error("Numeric literal must be finite.");
    return number(e.value);
}
RuntimeResult Runtime::evaluate_identifier(const IdentifierExpression& e) const {
    math::Number stored = 0;
    if (variables_.get(e.name, stored)) return number(std::move(stored));
    const std::string name = lower(e.name);
    using math::Number;
    if (name == "pi" || e.name == "π") return number(Number(math::PI_DECIMAL));
    if (name == "tau" || e.name == "τ") return number(Number(math::PI_DECIMAL) * 2);
    if (name == "e") return number(Number("2.718281828459045235360287471352662497757247093699959574966967"));
    if (name == "phi" || e.name == "φ" || name == "golden_ratio") return number((Number(1) + boost::multiprecision::sqrt(Number(5))) / 2);
    return error("Unknown constant or variable: '" + e.name + "'.");
}
RuntimeResult Runtime::evaluate_unary(const UnaryExpression& e) const {
    const auto value = evaluate_expression(*e.operand);
    if (!value.valid) return value;
    if (value.value.type != RuntimeValue::Type::Number) return error("Unary operator requires a number.");
    if (e.op == "+") return number(value.value.number);
    if (e.op == "-") return number(-value.value.number);
    return error("Unsupported unary operator: " + e.op);
}
RuntimeResult Runtime::evaluate_binary(const BinaryExpression& e) const {
    const auto left = evaluate_expression(*e.left); if (!left.valid) return left;
    const auto right = evaluate_expression(*e.right); if (!right.valid) return right;
    if (left.value.type != RuntimeValue::Type::Number || right.value.type != RuntimeValue::Type::Number) return error("Binary operators require numeric operands.");
    const auto& a = left.value.number; const auto& b = right.value.number; const auto& op = e.op;
    if (op == "=" || op == "==") return boolean(a == b);
    if (op == "!=" || op == "≠") return boolean(a != b);
    if (op == "<") return boolean(a < b);
    if (op == ">") return boolean(a > b);
    if (op == "<=" || op == "≤") return boolean(a <= b);
    if (op == ">=" || op == "≥") return boolean(a >= b);
    math::Result result;
    if (op == "+") result = math::add(a,b);
    else if (op == "-") result = math::subtract(a,b);
    else if (op == "*" || op == "×") result = math::multiply(a,b);
    else if (op == "/" || op == "÷") result = math::divide(a,b);
    else if (op == "%") result = math::modulo(a,b);
    else if (op == "^") result = math::power(a,b);
    else return error("Unsupported binary operator: " + op);
    return result.valid ? number(result.value) : error(result.error);
}
RuntimeResult Runtime::evaluate_factorial(const FactorialExpression& e) const {
    const auto value = evaluate_expression(*e.operand); if (!value.valid) return value;
    if (value.value.type != RuntimeValue::Type::Number) return error("Factorial requires a number.");
    const auto result = math::factorial(value.value.number);
    return result.valid ? number(result.value) : error(result.error);
}
RuntimeResult Runtime::evaluate_call(const CallExpression& e) const {
    std::vector<math::Number> args; args.reserve(e.arguments.size());
    for (const auto& arg : e.arguments) {
        const auto value = evaluate_expression(*arg); if (!value.valid) return value;
        if (value.value.type != RuntimeValue::Type::Number) return error("Math functions require numeric arguments.");
        args.push_back(value.value.number);
    }
    const auto result = math::call_function(e.callee, args);
    return result.valid ? number(result.value) : error(result.error);
}
RuntimeResult Runtime::error(std::string message) const {
    RuntimeResult r; r.valid = false; r.value.type = RuntimeValue::Type::Undefined; r.error = std::move(message); return r;
}
RuntimeResult Runtime::number(math::Number value) const {
    RuntimeResult r; r.valid = true; r.value.type = RuntimeValue::Type::Number; r.value.number = std::move(value); return r;
}
RuntimeResult Runtime::boolean(bool value) const {
    RuntimeResult r; r.valid = true; r.value.type = RuntimeValue::Type::Boolean; r.value.boolean = value; return r;
}
} // namespace mathlang
