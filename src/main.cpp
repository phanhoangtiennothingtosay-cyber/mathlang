#include "mathlang/assembler/assembler.hpp"
#include "mathlang/codegen/assembly_generator.hpp"
#include "mathlang/lexer.hpp"
#include "mathlang/parser.hpp"
#include "mathlang/runtime.hpp"
#include "mathlang/semantic.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
namespace {
constexpr const char* target_default="aarch64-linux-android24";
void help(){
    std::cout<<"MathLang 0.2.0 — ARM64 Hybrid Compiler\n\n"
      <<"mathlang run <file.mth>\nmathlang <file.mth>  (legacy run form)\n"
      <<"mathlang compile <file.mth> [-o file.smth] [--target triple]\n"
      <<"mathlang assemble <file.smth> [-o file.o] [--target triple] [--clang path]\n";
}
std::string read(const std::string&p){std::ifstream f(p,std::ios::binary);if(!f)throw std::runtime_error("Cannot read file: "+p);return {std::istreambuf_iterator<char>(f),std::istreambuf_iterator<char>()};}
std::unique_ptr<mathlang::Program> parse_file(const std::string&p){
    if(std::filesystem::path(p).extension()!=".mth")throw std::runtime_error("Expected a .mth source file.");
    const std::string source=read(p);
    mathlang::Lexer l(source);auto tokens=l.tokenize();
    for(const auto&t:tokens)if(t.type==mathlang::TokenType::Invalid)throw std::runtime_error("Invalid token '"+t.text+"' at position "+std::to_string(t.position)+".");
    mathlang::Parser parser(tokens);return parser.parse_program();
}
void check(const mathlang::Program&p){mathlang::SemanticAnalyzer s;auto r=s.analyze(p);if(!r.valid)throw std::runtime_error("Semantic Error: "+r.error);}
std::string opt(const std::vector<std::string>&v,const std::string&name,const std::string&fallback){
    for(std::size_t i=0;i+1<v.size();++i)if(v[i]==name)return v[i+1];
    const auto prefix=name+"=";for(const auto&s:v)if(s.rfind(prefix,0)==0)return s.substr(prefix.size());return fallback;
}
std::string output_name(const std::string&input,const std::string&ext){auto p=std::filesystem::path(input);p.replace_extension(ext);return p.string();}
int run(const std::string&p){auto program=parse_file(p);check(*program);mathlang::Runtime r;auto result=r.execute(*program,std::cout);if(!result.valid){std::cerr<<"Runtime Error: "<<result.error<<'\n';return 1;}return 0;}
int compile(const std::string&p,const std::vector<std::string>&args){
    auto program=parse_file(p);check(*program);mathlang::codegen::AssemblyTarget t;t.triple=opt(args,"--target",target_default);
    mathlang::codegen::AssemblyGenerator g;auto r=g.generate(*program,t);if(!r.success){std::cerr<<"Code Generation Error: "<<r.error<<'\n';return 1;}
    auto path=opt(args,"-o",output_name(p,".smth"));std::ofstream out(path,std::ios::binary);if(!out){std::cerr<<"Cannot write: "<<path<<'\n';return 1;}
    out<<r.assembly;if(!out){std::cerr<<"Write failed: "<<path<<'\n';return 1;}
    std::cout<<"Generated AArch64 assembly: "<<path<<"\nTarget: "<<t.triple<<" (AAPCS64)\nSource map entries: "<<r.source_mapping.entries().size()<<'\n';return 0;
}
int assemble(const std::string&p,const std::vector<std::string>&args){
    const auto out=opt(args,"-o",output_name(p,".o"));const auto target=opt(args,"--target",target_default);const auto clang=opt(args,"--clang","clang");
    mathlang::assembler::Assembler a;auto r=a.assemble(p,out,target,clang);if(!r.success){std::cerr<<"Assembler Error: "<<r.error<<'\n';return 1;}
    std::cout<<"Created AArch64 object file: "<<r.object.path<<'\n';return 0;
}
}
int main(int argc,char*argv[]){
    if(argc<2){help();return 1;}const std::string cmd=argv[1];
    if(cmd=="--help"||cmd=="-h"){help();return 0;}
    try{
        if(cmd=="run"){if(argc!=3){help();return 1;}return run(argv[2]);}
        if(cmd=="compile"||cmd=="assemble"){
            if(argc<3){help();return 1;}std::vector<std::string> a;for(int i=3;i<argc;++i)a.emplace_back(argv[i]);
            return cmd=="compile"?compile(argv[2],a):assemble(argv[2],a);
        }
        if(argc==2&&std::filesystem::path(cmd).extension()==".mth")return run(cmd);
        help();return 1;
    }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}
}
