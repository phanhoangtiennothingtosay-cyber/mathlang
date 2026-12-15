#include "mathlang/runtime/execution.hpp"
#include <boost/multiprecision/cpp_dec_float.hpp>
#include <cctype>
#include <stdexcept>
#include <utility>
#include <vector>
namespace mathlang::runtime {
namespace {std::string lower(std::string s){for(char&c:s)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));return s;}}
Value* RuntimeContext::make_number(const std::string&s){math::Number n(s);if(!boost::multiprecision::isfinite(n))throw std::runtime_error("Numeric literal must be finite.");return memory_.make_number(std::move(n));}
Value* RuntimeContext::load(const std::string&name){
    auto i=variables_.find(name);if(i!=variables_.end())return i->second;
    auto constant_name=lower(name);if(name=="π")constant_name="pi";else if(name=="τ")constant_name="tau";else if(constant_name=="phi"||name=="φ")constant_name="goldenratio";
    auto r=math::call_function(constant_name,{});if(r.valid)return memory_.make_number(r.value);
    throw std::runtime_error("Unknown constant or variable: '"+name+"'.");
}
void RuntimeContext::store(const std::string&name,const Value&v){if(name.empty())throw std::runtime_error("Variable name cannot be empty.");variables_[name]=memory_.allocate(v);}
Value* RuntimeContext::unary(const std::string&o,const Value&v){return memory_.allocate(MathRuntime::unary(o,v));}
Value* RuntimeContext::binary(const std::string&o,const Value&l,const Value&r){return memory_.allocate(MathRuntime::binary(o,l,r));}
Value* RuntimeContext::call(const std::string&f,void*const*a,std::size_t n){std::vector<const Value*> v;v.reserve(n);for(std::size_t i=0;i<n;++i){if(!a||!a[i])throw std::runtime_error("Null function argument.");v.push_back(static_cast<const Value*>(a[i]));}return memory_.allocate(MathRuntime::call(f,v));}
void RuntimeContext::reset()noexcept{variables_.clear();memory_.clear();errors_.clear();}
RuntimeErrorState& RuntimeContext::errors()noexcept{return errors_;}
const RuntimeErrorState& RuntimeContext::errors()const noexcept{return errors_;}
}
