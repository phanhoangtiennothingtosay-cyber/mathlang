#include "mathlang/runtime/memory.hpp"
#include <utility>
namespace mathlang::runtime {
Value* MemoryManager::allocate(Value v){auto p=std::make_unique<Value>(std::move(v));auto*r=p.get();values_.push_back(std::move(p));return r;}
Value* MemoryManager::make_number(math::Number v){return allocate(Value(std::move(v)));}
Value* MemoryManager::make_boolean(bool v){return allocate(Value(v));}
void MemoryManager::clear()noexcept{values_.clear();}
std::size_t MemoryManager::allocation_count()const noexcept{return values_.size();}
}
