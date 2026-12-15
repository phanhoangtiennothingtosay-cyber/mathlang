#pragma once
#include "mathlang/runtime/error.hpp"
#include "mathlang/runtime/math_runtime.hpp"
#include "mathlang/runtime/memory.hpp"
#include <cstddef>
#include <string>
#include <unordered_map>
namespace mathlang::runtime {
class RuntimeContext {
public:
    Value* make_number(const std::string& decimal);
    Value* load(const std::string& name);
    void store(const std::string& name,const Value& value);
    Value* unary(const std::string& operation,const Value& value);
    Value* binary(const std::string& operation,const Value& left,const Value& right);
    Value* call(const std::string& function,void* const* arguments,std::size_t count);
    void reset() noexcept;
    RuntimeErrorState& errors() noexcept;
    const RuntimeErrorState& errors() const noexcept;
private:
    MemoryManager memory_;
    std::unordered_map<std::string,Value*> variables_;
    RuntimeErrorState errors_;
};
}
