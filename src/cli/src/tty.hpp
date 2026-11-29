#pragma once
#include <cstdio>

#include <unistd.h>

namespace cli {

inline bool isTerminal(std::FILE *stream) {
  return isatty(fileno(stream)) != 0;
}

// Windows text mode translates line endings and stops at Ctrl-Z, which mangles piped input
inline void setBinaryMode(std::FILE *stream) {
  (void)stream;
}

} // namespace cli
