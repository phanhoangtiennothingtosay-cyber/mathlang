#include "mathlang/codegen/source_mapping.hpp"
namespace mathlang::codegen {
void SourceMapping::add(std::size_t s,std::size_t a){entries_.push_back({s,a});}
const std::vector<SourceMapEntry>& SourceMapping::entries() const noexcept{return entries_;}
}
