#include <csignal>
#include <filesystem>
#include <format>
#include <fstream>
#include <ios>
#include <sstream>
#include <string>
#include "pid-file.hpp"
#include "macrolight.hpp"


namespace fs = std::filesystem;

bool PidFile::kill() {
  if (auto n = pid()) {
    return ::kill(*n, SIGINT) == 0;
  }

  return false;
}

std::optional<int> PidFile::pid() {
  std::ifstream ifs(path());

  if (!ifs) return std::nullopt;

  std::string line;
  std::getline(ifs, line);
  std::istringstream iss(line);
  int pid = 0;

  // a pid of 0 or below would target the caller's own process group, or every process
  if (!(iss >> pid) || pid <= 0) return std::nullopt;

  return pid;
}

bool PidFile::exists() { return fs::exists(path()); }

void PidFile::write(int pid) { std::ofstream(path()) << std::to_string(pid); }

fs::path PidFile::path() const { return Omnicast::runtimeDir() / std::format("{}.pid", m_name); }

PidFile::PidFile(const std::string &name) : m_name(name) {}
