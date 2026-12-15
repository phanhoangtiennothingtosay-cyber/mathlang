#include "mathlang/codegen/arm64_backend.hpp"
#include <stdexcept>
namespace mathlang::codegen {
bool Arm64Backend::supports(const AssemblyTarget& target) noexcept {
    return target.architecture == "aarch64" &&
           target.triple.rfind("aarch64-linux", 0) == 0 &&
           target.abi == "AAPCS64" &&
           target.isa == "armv8-a";
}
bool AssemblyTarget::is_supported() const noexcept {
    return Arm64Backend::supports(*this);
}
std::string Arm64Backend::architecture_directive(const AssemblyTarget& target) {
    if (!supports(target)) {
        throw std::invalid_argument("Unsupported target: MathLang currently generates AArch64 ARMv8-A using AAPCS64.");
    }
    return ".arch " + target.isa;
}
}
