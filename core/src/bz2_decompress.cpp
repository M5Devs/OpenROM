#include "bz2_decompress.h"

#include "bzlib.h"

namespace openrom {

bool bz2_decompress(const uint8_t* data, size_t len, std::vector<uint8_t>& out) {
  out.clear();
  if (data == nullptr || len == 0) return false;

  bz_stream strm{};
  if (BZ2_bzDecompressInit(&strm, 0, 0) != BZ_OK) return false;
  strm.next_in = const_cast<char*>(reinterpret_cast<const char*>(data));
  strm.avail_in = static_cast<unsigned int>(len);

  char buffer[65536];
  int ret = BZ_OK;
  while (true) {
    strm.next_out = buffer;
    strm.avail_out = static_cast<unsigned int>(sizeof(buffer));
    ret = BZ2_bzDecompress(&strm);
    const size_t produced = sizeof(buffer) - strm.avail_out;
    if (produced > 0) out.insert(out.end(), buffer, buffer + produced);
    if (ret == BZ_STREAM_END) break;
    if (ret != BZ_OK) {
      BZ2_bzDecompressEnd(&strm);
      return false;
    }
    // No progress and the input is exhausted: the stream is truncated.
    if (strm.avail_in == 0 && produced == 0) {
      BZ2_bzDecompressEnd(&strm);
      return false;
    }
  }

  BZ2_bzDecompressEnd(&strm);
  return true;
}

}  // namespace openrom
