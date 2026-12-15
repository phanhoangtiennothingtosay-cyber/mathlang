#pragma once
#include "mathlang/assembler/object_file.hpp"
#include <string>
namespace mathlang::assembler {
struct AssembleResult { bool success=false; ObjectFile object; std::string error; };
class Assembler {
public:
    AssembleResult assemble(const std::string& source_path,const std::string& output_path,
        const std::string& target_triple="aarch64-linux-android24",const std::string& clang_path="clang") const;
};
}
