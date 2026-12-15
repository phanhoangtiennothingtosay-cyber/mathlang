#pragma once
#include <cstddef>
#include <vector>
namespace mathlang::codegen {
struct SourceMapEntry { std::size_t statement_index=0; std::size_t assembly_line=0; };
class SourceMapping {
public:
    void add(std::size_t statement_index,std::size_t assembly_line);
    const std::vector<SourceMapEntry>& entries() const noexcept;
private:
    std::vector<SourceMapEntry> entries_;
};
}
