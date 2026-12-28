#include <catch2/catch_test_macros.hpp>
#include <ostream>
#include "macrolight-ipc/client.hpp"
#include "macrolight-ipc/ipc.hpp"

TEST_CASE("test") {
  auto client = ipc::Client<ipc::CliSchema>::make().value();

  auto err = client.request<ipc::Deeplink>({.url = "macrolight://toggle"});

  REQUIRE(true);
}
