#pragma once
#include "mathlang/codegen/assembly_target.hpp"
#include <string>
namespace mathlang::codegen {
class Arm64Backend {
public:
    static bool supports(const AssemblyTarget& target) noexcept;
    static std::string architecture_directive(const AssemblyTarget& target);
};
}
