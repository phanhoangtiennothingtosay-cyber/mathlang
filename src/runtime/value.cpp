#include "mathlang/runtime/value.hpp"
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>
namespace mathlang::runtime {
Value::Value(math::Number n):storage_(std::move(n)){}
Value::Value(bool b):storage_(b){}
bool Value::is_number()const noexcept{return std::holds_alternative<math::Number>(storage_);}
bool Value::is_boolean()const noexcept{return std::holds_alternative<bool>(storage_);}
const math::Number& Value::as_number()const{if(!is_number())throw std::runtime_error("Value is not numeric.");return std::get<math::Number>(storage_);}
bool Value::as_boolean()const{if(!is_boolean())throw std::runtime_error("Value is not Boolean.");return std::get<bool>(storage_);}
std::string Value::to_string()const{if(is_boolean())return as_boolean()?"true":"false";std::ostringstream o;o<<std::setprecision(100)<<std::defaultfloat<<as_number();return o.str();}
}
