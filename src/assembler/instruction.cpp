#include "mathlang/assembler/instruction.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>
namespace mathlang::assembler {
namespace {
std::string trim(std::string s){
    auto a=std::find_if_not(s.begin(),s.end(),[](unsigned char c){return std::isspace(c)!=0;});
    if(a==s.end())return {};
    auto b=std::find_if_not(s.rbegin(),s.rend(),[](unsigned char c){return std::isspace(c)!=0;}).base();
    return std::string(a,b);
}
}
std::vector<InstructionLine> parse_lines(std::string_view source){
    std::vector<InstructionLine> out;std::istringstream in{std::string(source)};std::string s;
    while(std::getline(in,s)){s=trim(s);if(s.empty())out.push_back({LineKind::Empty,{}});
    else if(s[0]=='@'||s[0]=='#')out.push_back({LineKind::Comment,s});
    else if(s[0]=='.')out.push_back({LineKind::Directive,s});
    else if(s.back()==':')out.push_back({LineKind::Label,s});
    else out.push_back({LineKind::Instruction,s});}
    return out;
}
bool has_aarch64_arch_directive(const std::vector<InstructionLine>&v){
    return std::any_of(v.begin(),v.end(),[](const auto&l){return l.kind==LineKind::Directive&&l.text==".arch armv8-a";});
}
}
