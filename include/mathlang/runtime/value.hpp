#pragma once
#include "mathlang/math.hpp"
#include <string>
#include <variant>
namespace mathlang::runtime {
class Value {
public:
    explicit Value(math::Number number);
    explicit Value(bool boolean);
    bool is_number() const noexcept;
    bool is_boolean() const noexcept;
    const math::Number& as_number() const;
    bool as_boolean() const;
    std::string to_string() const;
private:
    std::variant<math::Number,bool> storage_;
};
}
