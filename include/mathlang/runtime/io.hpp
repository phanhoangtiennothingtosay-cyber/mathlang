#pragma once
#include "mathlang/runtime/value.hpp"
#include <iosfwd>
namespace mathlang::runtime::io {
void write_value(std::ostream& output,const Value& value);
void write_error(std::ostream& output,const char* message);
}
