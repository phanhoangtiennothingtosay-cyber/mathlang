#pragma once
#include "mathlang/runtime/value.hpp"
#include <string_view>
#include <vector>
namespace mathlang::runtime {
class MathRuntime {
public:
    static Value unary(std::string_view operation,const Value& operand);
    static Value binary(std::string_view operation,const Value& left,const Value& right);
    static Value call(std::string_view function,const std::vector<const Value*>& arguments);
};
}
