#include "mathlang/codegen/assembly_generator.hpp"
#include "mathlang/codegen/arm64_backend.hpp"
#include <ios>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>
namespace mathlang::codegen {
namespace {
std::string escaped(const std::string&s){
    std::ostringstream o;
    for(unsigned char c:s){
        if(c=='\\'||c=='"')o<<'\\';
        if(c=='\n')o<<"\\n";
        else if(c=='\r')o<<"\\r";
        else if(c=='\t')o<<"\\t";
        else o<<static_cast<char>(c);
    }
    return o.str();
}
class Generator {
public:
    explicit Generator(AssemblyTarget t):target_(std::move(t)){}
    CodegenResult run(const Program&p){
        if(!target_.is_supported())throw std::runtime_error("Only AArch64 Linux/Android targets using AAPCS64 are supported.");
        emit(Arm64Backend::architecture_directive(target_));emit(".text");emit(".p2align 2");emit(".global main");emit(".type main, %function");emit("main:");
        emit("    stp x29, x30, [sp, #-16]!");emit("    mov x29, sp");emit("    stp x19, x20, [sp, #-16]!");
        std::size_t i=0;for(const auto&s:p.statements){++i;map_.add(i,line_+1);statement(*s);}
        emit("    bl ml_runtime_status");emit("    mov w19, w0");emit("    bl ml_runtime_shutdown");emit("    mov w0, w19");
        emit("    ldp x19, x20, [sp], #16");emit("    ldp x29, x30, [sp], #16");emit("    ret");emit(".size main, .-main");
        std::ostringstream out;out<<text_.str();
        if(!strings_.empty()){out<<".section .rodata\n.p2align 3\n";for(std::size_t n=0;n<strings_.size();++n)out<<".LC"<<n<<":\n    .asciz \""<<escaped(strings_[n])<<"\"\n";}
        out<<".section .note.GNU-stack,\"\",%progbits\n";
        CodegenResult r;r.success=true;r.assembly=out.str();r.source_mapping=map_;return r;
    }
private:
    void emit(const std::string&s){text_<<s<<'\n';++line_;}
    std::string literal(const std::string&s){auto l=".LC"+std::to_string(strings_.size());strings_.push_back(s);return l;}
    void addr(const std::string&r,const std::string&l){emit("    adrp "+r+", "+l);emit("    add "+r+", "+r+", :lo12:"+l);}
    void statement(const Statement&s){
        if(const auto*a=dynamic_cast<const AssignmentStatement*>(&s)){expr(*a->value);emit("    mov x1, x0");addr("x0",literal(a->target));emit("    bl ml_store");return;}
        if(const auto*p=dynamic_cast<const PrintStatement*>(&s)){expr(*p->value);emit("    bl ml_print");return;}
        if(const auto*e=dynamic_cast<const ExpressionStatement*>(&s)){expr(*e->expression);emit("    bl ml_print");return;}
        throw std::runtime_error("Unsupported statement in AArch64 code generator.");
    }
    void expr(const Expression&e){
        if(const auto*n=dynamic_cast<const NumberExpression*>(&e)){addr("x0",literal(n->value.str(0,std::ios_base::fmtflags(0))));emit("    bl ml_number");return;}
        if(const auto*n=dynamic_cast<const IdentifierExpression*>(&e)){addr("x0",literal(n->name));emit("    bl ml_load");return;}
        if(const auto*n=dynamic_cast<const UnaryExpression*>(&e)){expr(*n->operand);emit("    mov x1, x0");addr("x0",literal(n->op));emit("    bl ml_unary");return;}
        if(const auto*n=dynamic_cast<const BinaryExpression*>(&e)){expr(*n->left);emit("    sub sp, sp, #16");emit("    str x0, [sp]");expr(*n->right);emit("    mov x2, x0");emit("    ldr x1, [sp]");emit("    add sp, sp, #16");addr("x0",literal(n->op));emit("    bl ml_binary");return;}
        if(const auto*n=dynamic_cast<const FactorialExpression*>(&e)){expr(*n->operand);emit("    mov x1, x0");addr("x0",literal("!"));emit("    bl ml_unary");return;}
        if(const auto*n=dynamic_cast<const CallExpression*>(&e)){
            const auto count=n->arguments.size();const auto frame=((count*8+15)/16)*16;
            if(frame>2048)throw std::runtime_error("Too many function arguments for this backend.");
            if(frame)emit("    sub sp, sp, #"+std::to_string(frame));
            for(std::size_t i=0;i<count;++i){expr(*n->arguments[i]);emit("    str x0, [sp, #"+std::to_string(i*8)+"]");}
            addr("x0",literal(n->callee));if(count)emit("    mov x1, sp");else emit("    mov x1, xzr");
            emit("    mov x2, #"+std::to_string(count));emit("    bl ml_call");if(frame)emit("    add sp, sp, #"+std::to_string(frame));return;
        }
        throw std::runtime_error("Unsupported expression in AArch64 code generator.");
    }
    AssemblyTarget target_;std::ostringstream text_;std::vector<std::string> strings_;SourceMapping map_;std::size_t line_=0;
};
}
CodegenResult AssemblyGenerator::generate(const Program&p,const AssemblyTarget&t) const{
    try{return Generator(t).run(p);}catch(const std::exception&e){CodegenResult r;r.error=e.what();return r;}
}
}
