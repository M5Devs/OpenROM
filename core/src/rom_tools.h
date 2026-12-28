#pragma once

#include <string>

namespace openrom {

std::string transform_rom_file(const std::string& path,
                               const std::string& output_dir,
                               const std::string& operation);

}  // namespace openrom
