#include "mathlang/assembler/assembler.hpp"
#include "mathlang/assembler/instruction.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
namespace mathlang::assembler {
namespace {
std::string quote(const std::string&s){std::string q="'";for(char c:s){if(c=='\'')q+="'\\''";else q+=c;}return q+"'";}
}
AssembleResult Assembler::assemble(const std::string&src,const std::string&out,const std::string&triple,const std::string&clang)const{
    AssembleResult r;
    if(triple.rfind("aarch64-linux",0)!=0){r.error="Target must be an AArch64 Linux/Android triple.";return r;}
    if(std::filesystem::path(src).extension()!=".smth"){r.error="Expected a .smth AArch64 assembly file.";return r;}
    std::ifstream in(src,std::ios::binary);if(!in){r.error="Cannot read assembly source: "+src;return r;}
    std::string text{std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>()};
    if(!has_aarch64_arch_directive(parse_lines(text))){r.error="Assembly source must declare .arch armv8-a.";return r;}
    std::filesystem::path dest(out);
    if(dest.has_parent_path()){std::error_code ec;std::filesystem::create_directories(dest.parent_path(),ec);if(ec){r.error="Cannot create output directory: "+ec.message();return r;}}
    const std::string cmd=quote(clang)+" --target="+quote(triple)+" -x assembler -c "+quote(src)+" -o "+quote(out);
    const int rc=std::system(cmd.c_str());if(rc!=0){r.error="Clang Integrated Assembler failed with exit status "+std::to_string(rc)+".";return r;}
    r.success=true;r.object={out,triple};return r;
}
}
