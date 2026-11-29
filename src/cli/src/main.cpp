#include "cli.hpp"
#include "common/common.hpp"


int main(int ac, char **av) {
  vicinae::enableUtf8();
  return CommandLineInterface::execute(ac, av);
}
