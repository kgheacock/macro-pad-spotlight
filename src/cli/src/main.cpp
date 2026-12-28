#include "cli.hpp"
#include "common/common.hpp"


int main(int ac, char **av) {
  macrolight::enableUtf8();
  return CommandLineInterface::execute(ac, av);
}
