cmake_minimum_required(VERSION 3.16)
set(PROJECT_NAME macrolight)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "14.4" CACHE STRING "Minimum macOS version to target")
project(${PROJECT_NAME} VERSION 1.0.0 LANGUAGES C CXX)

if (NOT APPLE)
	message(FATAL_ERROR "This fork only supports macOS")
endif()

set(LIB_NAMESPACE "macrolight")

if (QT_DIR)
	set(CMAKE_PREFIX_PATH ${QT_DIR} ${CMAKE_PREFIX_PATH})
	message(STATUS "Using QT installation at ${QT_DIR}")
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
include(GNUInstallDirs)
include(Git)
include(Utils)

# MacroLight build configuration options

option(BUILD_TESTS "Build test suites for various macrolight components" OFF)
option(IGNORE_CCACHE "Always ignore ccache/sccache even if installed" OFF)
option(LTO "Enable Link Time Optimization (LTO). This will result in better performance, but greatly increased compile time." OFF)
option(NOSTRIP "Never strip debug symbols from the binary, even in release mode. Note that symbols are never stripped for debug releases." OFF)
option(
	INSTALL_NODE_MODULES
	"Install required node_modules dependencies as part of the build process.
	You can turn this off if you have another way to install the node_modules,
	but they are still required build the project."
	ON
)

option(TYPESCRIPT_EXTENSIONS "Enable support for extensions built with React/Typescript (no browser involved)" ON)
option(PREFER_STATIC_LIBS "When available, link to a library statically instead of dynamically" OFF)

# Default for the USE_SYSTEM_* options below.
set(USE_SYSTEM_DEFAULT OFF)

option(USE_SYSTEM_CMARK_GFM "Use system cmark-gfm (github's fork of cmark) instead of the vendored copy under vendor/cmark-gfm" ${USE_SYSTEM_DEFAULT})
option(USE_SYSTEM_KF6 "Use system KDE syntax highlighting library for markdown code block highlight support" ${USE_SYSTEM_DEFAULT})
option(USE_SYSTEM_GLAZE "Use system glaze instead of fetching it. This is a header only library so only required at build time" OFF)
option(USE_SYSTEM_QT_KEYCHAIN "Use system qt-keychain instead of building it from source. Note: still depends on system libsecret." ${USE_SYSTEM_DEFAULT})
option(USE_SYSTEM_NUMEN "Use system version of the numen calculator backend, instead of fetching it" OFF)
option(LOCAL_AI "Build local transcription: whisper.cpp, parakeet and the macrolight-inference helper. Dictation with cloud models does not need it." OFF)
# whisper.cpp and parakeet ship together and share a single ggml, so they are always taken together:
# either both from the system or both fetched and built in tree.
set(USE_SYSTEM_INFERENCE_ENGINES AUTO CACHE STRING "Use the system whisper.cpp and parakeet (ON), fetch and build them (OFF), or use the system copies when both are found and fetch otherwise (AUTO)")
set_property(CACHE USE_SYSTEM_INFERENCE_ENGINES PROPERTY STRINGS AUTO ON OFF)
set(MIN_WHISPER_VERSION 1.9.2)

option(ENABLE_SANITIZERS "Enable ASan + UBSan for debug builds" OFF)
option(ENABLE_CLANG_TIDY "Run clang-tidy during compilation" OFF)
option(MACROLIGHT_DEV_MODE "Developer build: load QML from the source tree with live reload, use the local theme dir, keep debug output. Never enable for packaged builds." OFF)
option(AUTO_ENABLE_AUTOSTART "Register the app to start at login on first launch (currently macOS only)" ON)
option(ENABLE_ONBOARDING "Show the onboarding window on first launch" ON)

option(
	BUNDLE_SOULVER_CORE
	"Download the SoulverCore framework and bundle it with the app, making it the default calculator backend (macOS only)"
	ON
)

set(MACROLIGHT_BUNDLE_ID "com.keithheacock.macro-pad-spotlight" CACHE STRING "App identifier (macOS bundle id)")

if (ENABLE_CLANG_TIDY)
	set(CMAKE_CXX_CLANG_TIDY clang-tidy)
endif()

# disabled for now, as it seems to be incompatible with ccache, and as such slows us down more than anything
option(USE_PRECOMPILED_HEADERS "Use precompiled headers to speed up compilation" OFF)

set(LIB_DIR "${CMAKE_SOURCE_DIR}/src/lib")
set(EXTRA_DIR "${CMAKE_SOURCE_DIR}/extra")
set(THEME_DIR "${EXTRA_DIR}/themes")
set(MACROLIGHT_LIBEXEC_PATH ${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBEXECDIR}/macrolight)
set(MACROLIGHT_LIBEXEC_DIR ${CMAKE_INSTALL_LIBEXECDIR}/macrolight)

if (NOT QT_DIR AND NOT CMAKE_PREFIX_PATH)
	file(GLOB _qt_candidates "$ENV{HOME}/Qt/*/macos/lib/cmake/Qt6")
	if (_qt_candidates)
		list(SORT _qt_candidates COMPARE NATURAL ORDER DESCENDING)
		list(GET _qt_candidates 0 _qt_cmake_dir)
		get_filename_component(_qt_prefix "${_qt_cmake_dir}/../../.." ABSOLUTE)
		list(PREPEND CMAKE_PREFIX_PATH "${_qt_prefix}")
		message(STATUS "Using Qt from ${_qt_prefix}")
	endif()
endif()

find_program(BREW_EXECUTABLE brew)
if (BREW_EXECUTABLE)
	execute_process(
		COMMAND ${BREW_EXECUTABLE} --prefix
		OUTPUT_VARIABLE HOMEBREW_PREFIX
		OUTPUT_STRIP_TRAILING_WHITESPACE
		RESULT_VARIABLE _brew_status
	)
	if (NOT _brew_status EQUAL 0)
		set(HOMEBREW_PREFIX "")
	endif()
endif()

if (HOMEBREW_PREFIX)
	message(STATUS "Detected Homebrew prefix: ${HOMEBREW_PREFIX}")
	if (NOT QT_DIR AND NOT CMAKE_PREFIX_PATH AND EXISTS "${HOMEBREW_PREFIX}/opt/qt/lib/cmake/Qt6")
		list(PREPEND CMAKE_PREFIX_PATH "${HOMEBREW_PREFIX}/opt/qt")
	endif()
	include_directories(${HOMEBREW_PREFIX}/include)
	link_directories(${HOMEBREW_PREFIX}/lib)
endif()

# the Qt deploy API registers its support files on the first Qt6::Core scope seen
find_package(Qt6 6.9 REQUIRED COMPONENTS Core Qml)

set(QT_QML_GENERATE_QMLLS_INI ON)

if (NOT USE_SYSTEM_GLAZE)
	include(Glaze)
	import_glaze()
endif()

if (NOT USE_SYSTEM_KF6)
	include(KF6)
	import_kf6()
endif()

set(VENDOR_DIR ${CMAKE_SOURCE_DIR}/vendor)

include_directories(
    ${CMAKE_BINARY_DIR}
    ${CMAKE_SOURCE_DIR}/vendor
)

find_package(glaze)

add_subdirectory(${VENDOR_DIR}/sqlcipher)
add_subdirectory(${VENDOR_DIR}/pugixml)
add_subdirectory(${VENDOR_DIR}/zip)

add_subdirectory(src/mcp)
add_subdirectory(${LIB_DIR}/common)
add_subdirectory(${LIB_DIR}/script-command)
add_subdirectory(${LIB_DIR}/glyph)

add_subdirectory(${LIB_DIR}/xdgpp)
add_subdirectory(${LIB_DIR}/fuzzy)
add_subdirectory(${LIB_DIR}/crypto)

if (BUNDLE_SOULVER_CORE)
	add_subdirectory(${LIB_DIR}/soulver)
endif()

add_subdirectory(${LIB_DIR}/figura)

set(FIGURA_DIR ${CMAKE_SOURCE_DIR}/figura)

if (NOT LOCAL_AI)
	set(SYSTEM_INFERENCE_ENGINES OFF)
elseif (USE_SYSTEM_INFERENCE_ENGINES STREQUAL "AUTO")
	add_subdirectory(cmake/probes/inference-engines)
	set(SYSTEM_INFERENCE_ENGINES ${SYSTEM_INFERENCE_ENGINES_FOUND})
	if (NOT SYSTEM_INFERENCE_ENGINES)
		message(STATUS "Inference engines: system whisper.cpp/parakeet not found, fetching and building them")
	endif()
else()
	set(SYSTEM_INFERENCE_ENGINES ${USE_SYSTEM_INFERENCE_ENGINES})
endif()

if (SYSTEM_INFERENCE_ENGINES)
	# whisper.cpp < 1.9.4 misnames its config-version file, so a versioned find_package() rejects it
	find_package(whisper REQUIRED)
	if (WHISPER_VERSION VERSION_LESS MIN_WHISPER_VERSION)
		message(FATAL_ERROR "System whisper.cpp ${WHISPER_VERSION} is too old, ${MIN_WHISPER_VERSION} or newer is required")
	endif()
	find_package(parakeet REQUIRED)
	message(STATUS "Inference engines: using system whisper.cpp ${WHISPER_VERSION} and parakeet")
endif()

# End of MacroLight build configuration options

if (PREFER_STATIC_LIBS)
	set(CMAKE_FIND_LIBRARY_SUFFIXES ".a" ".so" ".dylib")
	set(BUILD_SHARED_LIBS OFF)
	set(USE_SYSTEM_CMARK_GFM OFF)
	set(USE_SYSTEM_QT_KEYCHAIN OFF)
endif()

if (NOT DEFINED MACROLIGHT_GIT_TAG)
	get_git_tag(MACROLIGHT_GIT_TAG)
endif()

if (NOT DEFINED MACROLIGHT_GIT_COMMIT_HASH)
	get_git_commit(MACROLIGHT_GIT_COMMIT_HASH)
endif()

if (DEFINED MACROLIGHT_PROVENANCE)
	message(STATUS "Provenance was explicitly set to ${MACROLIGHT_PROVENANCE}")
else()
	set(MACROLIGHT_PROVENANCE "local")
endif()

message(STATUS "MacroLight version: ${MACROLIGHT_GIT_TAG}")
message(STATUS "MacroLight commit hash: ${MACROLIGHT_GIT_COMMIT_HASH}")

set(MACROLIGHT_NODE_RUNTIME_VERSION "v22.23.1" CACHE STRING "Pinned node runtime used to run extensions")

# we only support apple silicon macs
set(_node_runtime_platform "darwin-arm64")
set(_node_runtime_sha256 "ef28d8fab2c0e4314522d4bb1b7173270aa3937e93b92cb7de79c112ac1fa953")

set(_node_runtime_archive_ext "tar.gz")

set(MACROLIGHT_NODE_RUNTIME_SHA256 "${_node_runtime_sha256}" CACHE STRING "sha256 of the node runtime archive")
set(MACROLIGHT_NODE_RUNTIME_URL
	"https://nodejs.org/dist/${MACROLIGHT_NODE_RUNTIME_VERSION}/node-${MACROLIGHT_NODE_RUNTIME_VERSION}-${_node_runtime_platform}.${_node_runtime_archive_ext}"
	CACHE STRING "URL of the node runtime archive")
set(MACROLIGHT_NODE_RUNTIME_TAR_MEMBER
	"node-${MACROLIGHT_NODE_RUNTIME_VERSION}-${_node_runtime_platform}/bin/node")

# always download the pinned runtime so the node version never depends on what the host has installed
option(MACROLIGHT_NODE_RUNTIME_DOWNLOAD "Run extensions with the pinned downloaded node runtime"
	ON)

get_cxx_compiler_name(CXX_COMPILER_NAME)

# Generate version header from template
configure_file(
	"${CMAKE_SOURCE_DIR}/cmake/version.h.in"
	"${CMAKE_BINARY_DIR}/generated/version.h"
	@ONLY
)

set(CMARK_LIBRARY "cmark-gfm")
set(CMARK_EXT_LIBRARY "cmark-gfm-extensions")

if (NOT USE_SYSTEM_QT_KEYCHAIN)
	include(QtKeychain)
	checkout_qt_keychain()
endif()

include(MathText)

include(MediaRemoteAdapter)

if (NOT USE_SYSTEM_CMARK_GFM)
	include(CMark)
	setup_vendored_cmark()
  set(CMARK_LIBRARY "libcmark-gfm_static")
  set(CMARK_EXT_LIBRARY "libcmark-gfm-extensions_static")
endif()

if (TYPESCRIPT_EXTENSIONS)
	add_subdirectory(src/typescript)
	add_compile_definitions(HAS_TYPESCRIPT_EXTENSIONS=1)
endif()

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

message(STATUS "Configured build type ${CMAKE_BUILD_TYPE}")

set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g3 -O0")

add_compile_options(-Wall -Wextra -Wpedantic -Wno-unused-parameter -Wno-missing-field-initializers)

if (ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE MATCHES "Debug")
	message(STATUS "Sanitizers enabled (ASan + UBSan)")
	# glaze has issues with ubsan+variants
	#add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
	add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
	add_link_options(-fsanitize=address)
	add_compile_definitions(DEBUG=1)
endif()

set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo ReleaseHost)

if (${CMAKE_BUILD_TYPE} MATCHES "Debug")
	add_compile_definitions(DEBUG=1)
else()
	add_compile_definitions(DEBUG=0)
endif()

set(BUILD_INFO "${CXX_COMPILER_NAME} ${CMAKE_CXX_COMPILER_VERSION} - ${CMAKE_BUILD_TYPE}")

find_program(CCACHE ccache)
find_program(SCCACHE sccache)

if (LTO)
	set(BUILD_INFO "${BUILD_INFO} - LTO")
	message(STATUS "Link Time Optimization (LTO) is enabled")
	add_compile_options(-flto=auto)
	add_link_options(-flto=auto)
endif()

if (NOT IGNORE_CCACHE)
	if (CCACHE)
		set(COMPILER_CACHE "${CCACHE}")
	elseif (SCCACHE)
		set(COMPILER_CACHE "${SCCACHE}")
	endif()

	if (COMPILER_CACHE)
		message(STATUS "Using compiler cache: ${COMPILER_CACHE}")
		set(CMAKE_C_COMPILER_LAUNCHER "${COMPILER_CACHE}")
		set(CMAKE_CXX_COMPILER_LAUNCHER "${COMPILER_CACHE}")
	endif()
endif()

add_compile_definitions(BUILD_INFO="${BUILD_INFO}")
add_subdirectory(src/cli)
add_subdirectory(src/server)
if (LOCAL_AI)
	add_subdirectory(src/inference)
endif()

