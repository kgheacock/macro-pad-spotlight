#include <catch2/catch_test_macros.hpp>
#include "script-command.hpp"

TEST_CASE("Optional fields are parsed correctly") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test Command
# @macrolight.mode inline
# @macrolight.author John Doe
# @macrolight.authorURL https://example.com
# @macrolight.description This is a test script
# @macrolight.refreshTime 5m
# @macrolight.currentDirectoryPath /tmp/test
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(result->author.has_value());
  REQUIRE(result->author.value() == "John Doe");
  REQUIRE(result->authorUrl.has_value());
  REQUIRE(result->authorUrl.value() == "https://example.com");
  REQUIRE(result->description.has_value());
  REQUIRE(result->description.value() == "This is a test script");
  REQUIRE(result->refreshTime.has_value());
  REQUIRE(result->refreshTime.value() == 300);
  REQUIRE(result->currentDirectoryPath.has_value());
  REQUIRE(result->currentDirectoryPath.value() == "/tmp/test");
}

TEST_CASE("Keywords field parses JSON array") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
# @macrolight.keywords ["search", "web", "google"]
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(result->keywords.size() == 3);
  REQUIRE(result->keywords[0] == "search");
  REQUIRE(result->keywords[1] == "web");
  REQUIRE(result->keywords[2] == "google");
}

TEST_CASE("Empty keywords array") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
# @macrolight.keywords []
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(result->keywords.empty());
}

TEST_CASE("Keywords with single item") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
# @macrolight.keywords ["search"]
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(result->keywords.size() == 1);
  REQUIRE(result->keywords[0] == "search");
}

TEST_CASE("Script without keywords has empty vector") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(result->keywords.empty());
}

TEST_CASE("Invalid keywords JSON should fail") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
# @macrolight.keywords [invalid json
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(!result.has_value());
  REQUIRE(result.error().contains("Failed to parse keywords"));
}

TEST_CASE("Keywords in raycast scope should fail") {
  const char *source = R"(#!/bin/bash
# @raycast.schemaVersion 1
# @raycast.title Test
# @raycast.keywords ["search", "web"]
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(!result.has_value());
  REQUIRE(result.error().contains("keywords field is only supported in @macrolight scope"));
}

TEST_CASE("Exec field parses JSON array") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
# @macrolight.exec ["/bin/bash", "-e"]
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(result->exec.size() == 2);
  REQUIRE(result->exec[0] == "/bin/bash");
  REQUIRE(result->exec[1] == "-e");
}

TEST_CASE("Exec field is optional") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(result->exec.empty());
}

TEST_CASE("Exec in raycast scope should fail") {
  const char *source = R"(#!/bin/bash
# @raycast.schemaVersion 1
# @raycast.title Test
# @raycast.exec ["/bin/bash"]
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(!result.has_value());
  REQUIRE(result.error().contains("exec field is only supported in @macrolight scope"));
}

TEST_CASE("Terminal directive parses all fields") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
# @macrolight.mode terminal
# @macrolight.terminal {"hold": false, "title": "My Terminal", "appId": "com.example.term", "workingDirectory": "/tmp"}
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(result->terminal.has_value());
  REQUIRE(result->terminal->hold.has_value());
  REQUIRE(result->terminal->hold.value() == false);
  REQUIRE(result->terminal->title.has_value());
  REQUIRE(result->terminal->title.value() == "My Terminal");
  REQUIRE(result->terminal->appId.has_value());
  REQUIRE(result->terminal->appId.value() == "com.example.term");
  REQUIRE(result->terminal->workingDirectory.has_value());
  REQUIRE(result->terminal->workingDirectory.value() == "/tmp");
}

TEST_CASE("Terminal directive with partial fields") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
# @macrolight.mode terminal
# @macrolight.terminal {"hold": false}
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(result->terminal.has_value());
  REQUIRE(result->terminal->hold.has_value());
  REQUIRE(result->terminal->hold.value() == false);
  REQUIRE(!result->terminal->title.has_value());
  REQUIRE(!result->terminal->appId.has_value());
  REQUIRE(!result->terminal->workingDirectory.has_value());
}

TEST_CASE("Terminal directive is optional") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
# @macrolight.mode terminal
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(result.has_value());
  REQUIRE(!result->terminal.has_value());
}

TEST_CASE("Invalid terminal JSON should fail") {
  const char *source = R"(#!/bin/bash
# @macrolight.schemaVersion 1
# @macrolight.title Test
# @macrolight.terminal {invalid
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(!result.has_value());
  REQUIRE(result.error().contains("Failed to parse terminal"));
}

TEST_CASE("Terminal in raycast scope should fail") {
  const char *source = R"(#!/bin/bash
# @raycast.schemaVersion 1
# @raycast.title Test
# @raycast.terminal {"hold": false}
)";
  auto result = script_command::ScriptCommand::parse(source);
  REQUIRE(!result.has_value());
  REQUIRE(result.error().contains("terminal field is only supported in @macrolight scope"));
}
