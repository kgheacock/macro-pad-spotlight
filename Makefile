# macOS only

BUILD_DIR						:= build
BIN_DIR							:= build/bin
RM							:= rm
TAG 							:= $(shell git describe --tags --abbrev=0)
FIGURA_CC						:= $(BIN_DIR)/figura
SHELL							:= /bin/sh
APPLE_BUNDLE_ID						:= com.keithheacock.macro-pad-spotlight
PRESET_OS						:= macos

release:
	cmake --preset $(PRESET_OS)-release
	cmake --build --preset $(PRESET_OS)-release
.PHONY: release

host-optimized:
	CXXFLAGS="${CXXFLAGS} -march=native" cmake -G Ninja -DCMAKE_BUILD_TYPE=Release -DLTO=ON -B build
	cmake --build $(BUILD_DIR)
.PHONY: optimized

relwithdebinfo:
	cmake -GNinja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DBUILD_TESTS=ON -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR)
.PHONY: relwithdebinfo

dev-configure:
	cmake --preset $(PRESET_OS)-dev -B $(BUILD_DIR)
.PHONY: dev-configure

dev-build: dev-configure
	cmake --build $(BUILD_DIR)
.PHONY: dev-build

dev-run: dev-build
	$(BUILD_DIR)/bin/macrolight server --replace --open
.PHONY: dev-run

dev: dev-run
.PHONY: dev

preview:
	cmake --preset $(PRESET_OS)-preview
	cmake --build --preset $(PRESET_OS)-preview
.PHONY: preview

debug:
	cmake --preset $(PRESET_OS)-debug
	cmake --build --preset $(PRESET_OS)-debug
.PHONY: debug

qmllint:
	cmake --build $(BUILD_DIR) --target all_qmllint
.PHONY: qmllint

update-translations:
	cmake --preset $(PRESET_OS)-debug
	cmake --build --preset $(PRESET_OS)-debug --target update_translations
.PHONY: update-translations

check-translations: update-translations
	git diff --exit-code -- src/server/translations
.PHONY: check-translations

mac-bundle:
	./scripts/macdeploy.sh $(BUILD_DIR)
.PHONY: mac-bundle

dmg: mac-bundle
	./scripts/mkdmg.sh $(BUILD_DIR)
.PHONY: dmg

verify-dmg:
	./scripts/verify-dmg.sh $(BUILD_DIR)/Vicinae.dmg
.PHONY: verify-dmg

mac-deps:
	@./scripts/macos-setup.sh
.PHONY: mac-deps

debug-tidy:
	# we need to run tidy with clang to avoid false positives
	CC=clang CXX=clang++ cmake -G Ninja -DLTO=OFF -DENABLE_PREVIEW_FEATURES=ON -DENABLE_SANITIZERS=ON -DENABLE_CLANG_TIDY=ON -DBUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Debug -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR)
.PHONY: debug-tidy

genicon:
	node scripts/generate-icons.js
.PHONY: genicon

emoji:
	$(MAKE) -C src/lib/glyph gen-db
.PHONY: emoji

install:
	cmake --install $(BUILD_DIR)
.PHONY: install

test:
	./$(BIN_DIR)/vicinae-glyph-tests
	./$(BIN_DIR)/vicinae-fuzzy-tests
	#./$(BIN_DIR)/vicinae-server-tests
	QT_QPA_PLATFORM=offscreen ./$(BIN_DIR)/vicinae-document-tests
	QT_QPA_PLATFORM=offscreen ./$(BIN_DIR)/vicinae-notes-tests
	./$(BIN_DIR)/xdgpp-tests
	./$(BIN_DIR)/scriptcommand-tests
	./$(BIN_DIR)/vicinae-crypto-tests
.PHONY: test

static:
	cmake -G Ninja -DPREFER_STATIC_LIBS=ON -DCMAKE_BUILD_TYPE=Release -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR)
.PHONY: static

NPROC := $(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
CLANG_FORMAT := $(shell command -v clang-format 2>/dev/null || echo /opt/homebrew/opt/llvm/bin/clang-format)

qmlformat:
	find ./src -type f -name '*.qml' -print0 | xargs -0 -n 10 -P $(NPROC) qmlformat -i
.PHONY: qmlformat

tsfmt:
	cd src/typescript && biome format --write .
.PHONY: tsfmt

clang-format:
	find ./src -type f \( -name '*.cpp' -o -name '*.hpp' -o -name '*.mm' \) -print0 | xargs -0 -n 10 -P $(NPROC) clang-format -i
.PHONY: clang-format

format: qmlformat tsfmt clang-format
.PHONY: format

check-format:
	find ./src -type f \( -name '*.cpp' -o -name '*.hpp' -o -name '*.mm' \) -print0 | xargs -0 -n 10 -P $(NPROC) $(CLANG_FORMAT) --dry-run -Werror
.PHONY: check-format

bump-patch:
	./scripts/bump_version.sh patch
.PHONY: bump-patch

bump-minor:
	./scripts/bump_version.sh minor
.PHONY: bump-minor

bump-major:
	./scripts/bump_version.sh major
.PHONY: bump-major

# reset all macOS permission grants
tcc-reset:
	tccutil reset All $(APPLE_BUNDLE_ID)
.PHONY: tcc-reset

clean:
	rm -rf $(BUILD_DIR)
	$(RM) -rf ./src/typescript/api/node_modules
	$(RM) -rf ./src/typescript/api/dist
	$(RM) -rf ./src/typescript/api/src/proto
	$(RM) -rf ./src/typescript/extension-manager/dist/
	$(RM) -rf ./src/typescript/extension-manager/node_modules
	$(RM) -rf ./src/typescript/extension-manager/src/proto
	$(RM) -rf ./scripts/.tmp
	$(RM) -rf ./src/lib/*/build
.PHONY: clean

figen:
	$(FIGURA_CC) compile ./figura/tsapi.fig --client typescript --output ./src/typescript/api/src/api/proto/api.ts
	$(FIGURA_CC) compile ./figura/tsapi.fig --client typescript --output ./src/typescript/extension-manager/src/proto/api.ts
.PHONY:
	figen

re: clean release
.PHONY: re

redev: clean dev
.PHONY: redev
