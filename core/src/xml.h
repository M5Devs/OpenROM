#pragma once

#include <functional>
#include <string>
#include <vector>

namespace openrom::xml {

struct Attribute {
  std::string name;
  std::string value;
};

struct StartElement {
  std::string name;
  std::vector<Attribute> attributes;
  bool self_closing = false;
};

using StartHandler = std::function<void(const StartElement&)>;
using EndHandler = std::function<void(const std::string&)>;
using TextHandler = std::function<void(const std::string&)>;

std::string decode_entities(const std::string& value);

bool scan_file(const std::string& path, const StartHandler& on_start,
               const EndHandler& on_end, const TextHandler& on_text,
               std::string& error);

}  // namespace openrom::xml
