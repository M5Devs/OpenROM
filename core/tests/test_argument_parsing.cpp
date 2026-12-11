#include "catch.hpp"

#include <string>
#include <vector>

#include "converter.h"

using namespace openrom;

TEST_CASE("cleanCommandArgs strips literal surrounding quotes") {
  const std::vector<std::string> input = {
      "chdman", "createcd", "-i", "\"/path/to/my game.cue\"", "-o",
      "\"/path/to/my game.chd\""};
  const std::vector<std::string> expected = {
      "chdman", "createcd", "-i", "/path/to/my game.cue", "-o",
      "/path/to/my game.chd"};
  CHECK(clean_command_args(input) == expected);
}

TEST_CASE("cleanCommandArgs strips single quotes") {
  const std::vector<std::string> input = {
      "maxcso", "'/path/to/rom.iso'", "-o", "'/path/to/rom.cso'"};
  CHECK(clean_command_args(input) ==
        std::vector<std::string>{"maxcso", "/path/to/rom.iso", "-o",
                                 "/path/to/rom.cso"});
}

TEST_CASE("splitCommandArgs tokenizes quoted Windows paths") {
  const std::string command =
      "chdman createcd -i \"C:\\My Games\\game.cue\" -o "
      "\"C:\\My Games\\game.chd\" --compression cdlz,cdfl";
  CHECK(split_command_args(command) ==
        std::vector<std::string>{"chdman", "createcd", "-i",
                                 "C:\\My Games\\game.cue", "-o",
                                 "C:\\My Games\\game.chd", "--compression",
                                 "cdlz,cdfl"});
}

TEST_CASE("splitCommandArgs handles mixed quotes and bare args") {
  const std::string command =
      "nintool convert 'my disc/game.gcz' \"out dir/game.iso\"";
  CHECK(split_command_args(command) ==
        std::vector<std::string>{"nintool", "convert", "my disc/game.gcz",
                                 "out dir/game.iso"});
}
