#include "mcp.hpp"
#include <array>
#include <cstring>
#include <format>
#include "common/common.hpp"

#include <cerrno>
#include <unistd.h>

namespace cli {

static constexpr const char *HELPER_PROGRAM = "macrolight-mcp";


std::expected<int, std::string> runMcpServer() {
  const auto path = macrolight::findHelperProgram(HELPER_PROGRAM);
  if (!path) return std::unexpected(std::format("Could not find the {} helper", HELPER_PROGRAM));

  const std::string name = path->filename().string();
  const auto argv = std::to_array<char *>({const_cast<char *>(name.c_str()), nullptr});
  execv(path->c_str(), argv.data());
  return std::unexpected(std::format("Failed to start {}: {}", HELPER_PROGRAM, std::strerror(errno)));
}


} // namespace cli
