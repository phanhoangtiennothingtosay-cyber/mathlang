#pragma once
#include "mathlang/runtime/value.hpp"
#include <cstddef>
#include <memory>
#include <vector>
namespace mathlang::runtime {
class MemoryManager {
public:
    Value* allocate(Value value);
    Value* make_number(math::Number value);
    Value* make_boolean(bool value);
    void clear() noexcept;
    std::size_t allocation_count() const noexcept;
private:
    std::vector<std::unique_ptr<Value>> values_;
};
}
