#pragma once
#include <string>
namespace mathlang::codegen {
struct AssemblyTarget {
    std::string triple = "aarch64-linux-android24";
    std::string architecture = "aarch64";
    std::string abi = "AAPCS64";
    std::string isa = "armv8-a";
    bool is_supported() const noexcept;
};
}
