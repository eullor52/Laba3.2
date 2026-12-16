# GNU Make wrapper around the root CMake project.
# Run from the repository root:  make / make gui / make test

CMAKE      ?= cmake
CTEST      ?= ctest
BUILD_DIR  ?= build
BUILD_TYPE ?= Debug
BUILD_GUI  ?= ON
BUILD_TESTS?= ON

NINJA_HINT ?= C:/Qt/Tools/Ninja/ninja.exe
QT_PREFIX  ?= C:/Qt/6.12.0/mingw_64
GTEST_PREFIX ?= C:/vcpkg/installed/x64-mingw-dynamic

ifeq ($(OS),Windows_NT)
  EXE := .exe
else
  EXE :=
endif

ifeq ($(GENERATOR),)
  ifneq ($(wildcard $(NINJA_HINT)),)
    GENERATOR := Ninja
    CMAKE_MAKE_PROGRAM ?= $(NINJA_HINT)
  else
    GENERATOR := MinGW Makefiles
  endif
endif

CMAKE_PREFIX_PATH ?= $(QT_PREFIX);$(GTEST_PREFIX)

CMAKE_CONFIG_FLAGS := \
	-G "$(GENERATOR)" \
	-DCMAKE_BUILD_TYPE=$(BUILD_TYPE) \
	-DLAB3_BUILD_GUI=$(BUILD_GUI) \
	-DLAB3_BUILD_TESTS=$(BUILD_TESTS) \
	-DCMAKE_PREFIX_PATH="$(CMAKE_PREFIX_PATH)"

ifneq ($(CMAKE_MAKE_PROGRAM),)
  CMAKE_CONFIG_FLAGS += -DCMAKE_MAKE_PROGRAM="$(CMAKE_MAKE_PROGRAM)"
endif

ifneq ($(CMAKE_CXX_COMPILER),)
  CMAKE_CONFIG_FLAGS += -DCMAKE_CXX_COMPILER="$(CMAKE_CXX_COMPILER)"
endif

ifneq ($(CMAKE_C_COMPILER),)
  CMAKE_CONFIG_FLAGS += -DCMAKE_C_COMPILER="$(CMAKE_C_COMPILER)"
endif

BUILD_FLAGS := --config $(BUILD_TYPE) --parallel

.PHONY: all help configure gui tests test run clean distclean rebuild

all: configure
	$(CMAKE) --build "$(BUILD_DIR)" $(BUILD_FLAGS)

help:
	@echo "lab3.2 CMake wrapper"
	@echo "  make            configure and build GUI + tests"
	@echo "  make gui        configure and build the Qt application"
	@echo "  make tests      configure and build lab_tests"
	@echo "  make test       build tests and run ctest"
	@echo "  make run        build and start the GUI"
	@echo "  make configure  run CMake only"
	@echo "  make clean      remove build artifacts, keep the cache"
	@echo "  make distclean  delete $(BUILD_DIR)/"
	@echo "  make rebuild    distclean + all"
	@echo "Variables: BUILD_DIR BUILD_TYPE BUILD_GUI BUILD_TESTS GENERATOR CMAKE_PREFIX_PATH"

configure:
	$(CMAKE) -S . -B "$(BUILD_DIR)" $(CMAKE_CONFIG_FLAGS)

gui:
	$(CMAKE) -S . -B "$(BUILD_DIR)" $(CMAKE_CONFIG_FLAGS) -DLAB3_BUILD_GUI=ON
	$(CMAKE) --build "$(BUILD_DIR)" --target lab3_2 $(BUILD_FLAGS)

tests:
	$(CMAKE) -S . -B "$(BUILD_DIR)" $(CMAKE_CONFIG_FLAGS) -DLAB3_BUILD_TESTS=ON
	$(CMAKE) --build "$(BUILD_DIR)" --target lab_tests $(BUILD_FLAGS)

test: tests
	$(CTEST) --test-dir "$(BUILD_DIR)" --output-on-failure -C $(BUILD_TYPE)

run: gui
	"$(BUILD_DIR)/bin/lab3_2$(EXE)"

clean:
	$(CMAKE) --build "$(BUILD_DIR)" --target clean --config $(BUILD_TYPE)

distclean:
	$(CMAKE) -E rm -rf "$(BUILD_DIR)"

rebuild: distclean all
