#pragma once
#include <string>
#include <string_view>
#include <vector>
namespace mathlang::assembler {
enum class LineKind { Empty,Comment,Directive,Label,Instruction };
struct InstructionLine { LineKind kind=LineKind::Empty; std::string text; };
std::vector<InstructionLine> parse_lines(std::string_view source);
bool has_aarch64_arch_directive(const std::vector<InstructionLine>& lines);
}
