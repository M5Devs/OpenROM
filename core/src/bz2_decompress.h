#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace openrom {

// Decompresses a complete bzip2 stream into `out`. Returns false on any error
// (invalid stream, truncated input, out of memory).
bool bz2_decompress(const uint8_t* data, size_t len, std::vector<uint8_t>& out);

}  // namespace openrom
