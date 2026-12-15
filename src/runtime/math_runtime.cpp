#include "mathlang/runtime/math_runtime.hpp"
#include <stdexcept>
namespace mathlang::runtime {
namespace { Value result_value(const math::Result&r){if(!r.valid)throw std::runtime_error(r.error);return Value(r.value);} }
Value MathRuntime::unary(std::string_view o,const Value&v){const auto&n=v.as_number();if(o=="+")return Value(n);if(o=="-")return Value(-n);if(o=="!")return result_value(math::factorial(n));throw std::runtime_error("Unsupported unary operator: "+std::string(o));}
Value MathRuntime::binary(std::string_view o,const Value&l,const Value&r){
    const auto&a=l.as_number();const auto&b=r.as_number();
    if(o=="="||o=="==")return Value(a==b);if(o=="!="||o=="≠")return Value(a!=b);if(o=="<")return Value(a<b);if(o==">")return Value(a>b);if(o=="<="||o=="≤")return Value(a<=b);if(o==">="||o=="≥")return Value(a>=b);
    if(o=="+")return result_value(math::add(a,b));if(o=="-")return result_value(math::subtract(a,b));if(o=="*"||o=="×")return result_value(math::multiply(a,b));if(o=="/"||o=="÷")return result_value(math::divide(a,b));if(o=="%")return result_value(math::modulo(a,b));if(o=="^")return result_value(math::power(a,b));
    throw std::runtime_error("Unsupported binary operator: "+std::string(o));
}
Value MathRuntime::call(std::string_view f,const std::vector<const Value*>&args){std::vector<math::Number> n;n.reserve(args.size());for(auto*p:args){if(!p)throw std::runtime_error("Null function argument.");n.push_back(p->as_number());}return result_value(math::call_function(f,n));}
}
