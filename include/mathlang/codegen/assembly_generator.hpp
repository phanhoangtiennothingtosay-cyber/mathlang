#pragma once
#include "mathlang/ast.hpp"
#include "mathlang/codegen/assembly_target.hpp"
#include "mathlang/codegen/source_mapping.hpp"
#include <string>
namespace mathlang::codegen {
struct CodegenResult { bool success=false; std::string assembly; std::string error; SourceMapping source_mapping; };
class AssemblyGenerator {
public:
    CodegenResult generate(const Program& program,const AssemblyTarget& target=AssemblyTarget{}) const;
};
}
