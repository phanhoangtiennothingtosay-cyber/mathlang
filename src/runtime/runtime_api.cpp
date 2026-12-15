#include "mathlang/runtime/runtime_api.hpp"
#include "mathlang/runtime/execution.hpp"
#include "mathlang/runtime/io.hpp"
#include <exception>
#include <iostream>
#include <stdexcept>
namespace {
mathlang::runtime::RuntimeContext& ctx(){static mathlang::runtime::RuntimeContext c;return c;}
template<class F>void* guard_value(F&&f)noexcept{try{return f();}catch(const std::exception&e){ctx().errors().set(e.what());}catch(...){ctx().errors().set("Unknown MathLang runtime exception.");}return nullptr;}
template<class F>void guard_void(F&&f)noexcept{try{f();}catch(const std::exception&e){ctx().errors().set(e.what());}catch(...){ctx().errors().set("Unknown MathLang runtime exception.");}}
}
extern "C" void* ml_number(const char*s){return guard_value([&]()->void*{if(!s)throw std::runtime_error("Null number text.");return ctx().make_number(s);});}
extern "C" void* ml_load(const char*s){return guard_value([&]()->void*{if(!s)throw std::runtime_error("Null variable name.");return ctx().load(s);});}
extern "C" void ml_store(const char*n,void*v){guard_void([&]{if(!n||!v)throw std::runtime_error("Invalid assignment operands.");ctx().store(n,*static_cast<const mathlang::runtime::Value*>(v));});}
extern "C" void* ml_unary(const char*o,void*v){return guard_value([&]()->void*{if(!o||!v)throw std::runtime_error("Invalid unary operands.");return ctx().unary(o,*static_cast<const mathlang::runtime::Value*>(v));});}
extern "C" void* ml_binary(const char*o,void*l,void*r){return guard_value([&]()->void*{if(!o||!l||!r)throw std::runtime_error("Invalid binary operands.");return ctx().binary(o,*static_cast<const mathlang::runtime::Value*>(l),*static_cast<const mathlang::runtime::Value*>(r));});}
extern "C" void* ml_call(const char*f,void*const*a,std::size_t n){return guard_value([&]()->void*{if(!f)throw std::runtime_error("Null function name.");return ctx().call(f,a,n);});}
extern "C" void ml_print(void*v){guard_void([&]{if(!v)throw std::runtime_error("Cannot print invalid value.");mathlang::runtime::io::write_value(std::cout,*static_cast<const mathlang::runtime::Value*>(v));});}
extern "C" int ml_runtime_status(){if(!ctx().errors().has_error())return 0;mathlang::runtime::io::write_error(std::cerr,ctx().errors().message().c_str());return 1;}
extern "C" void ml_runtime_shutdown(){ctx().reset();}
