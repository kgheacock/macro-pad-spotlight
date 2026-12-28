#include "local-socket.hpp"
#include <format>

#include <cerrno>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

namespace cli {


std::expected<LocalSocket, std::string> LocalSocket::connect(const std::string &name) {
  int const fd = socket(AF_UNIX, SOCK_STREAM, 0);
  if (fd == -1) return std::unexpected(std::format("Failed to create socket: {}", strerror(errno)));

  struct sockaddr_un addr{.sun_family = AF_UNIX};
  strncpy(addr.sun_path, name.data(), sizeof(addr.sun_path) - 1);

  if (::connect(fd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) == -1) {
    ::close(fd);
    return std::unexpected(std::format("Failed to connect to {}: {}", name, strerror(errno)));
  }

  return LocalSocket(fd);
}

LocalSocket::~LocalSocket() {
  if (m_fd >= 0) ::close(m_fd);
}

LocalSocket::LocalSocket(LocalSocket &&other) noexcept : m_fd(other.m_fd) { other.m_fd = -1; }

LocalSocket &LocalSocket::operator=(LocalSocket &&other) noexcept {
  if (this != &other) {
    if (m_fd >= 0) ::close(m_fd);
    m_fd = other.m_fd;
    other.m_fd = -1;
  }
  return *this;
}

bool LocalSocket::writeAll(const void *data, size_t n) {
  const char *p = static_cast<const char *>(data);
  size_t total = 0;
  while (total < n) {
    auto sent = ::send(m_fd, p + total, n - total, 0);
    if (sent <= 0) return false;
    total += static_cast<size_t>(sent);
  }
  return true;
}

bool LocalSocket::readAll(void *data, size_t n) {
  char *p = static_cast<char *>(data);
  size_t total = 0;
  while (total < n) {
    auto got = ::recv(m_fd, p + total, n - total, 0);
    if (got <= 0) return false;
    total += static_cast<size_t>(got);
  }
  return true;
}


} // namespace cli
