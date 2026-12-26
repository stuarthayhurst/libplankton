#Changes must be synced with Ammonite (https://github.com/stuarthayhurst/ammonite-engine)

SHELL := bash -O globstar
TIDY ?= clang-tidy

BUILD_DIR ?= build
OBJECT_DIR := $(BUILD_DIR)/objects
PREFIX_DIR ?= /usr/local
INSTALL_DIR ?= $(PREFIX_DIR)/lib
HEADER_DIR ?= $(PREFIX_DIR)/include
PKG_CONF_INSTALL_DIR ?= $(INSTALL_DIR)/pkgconfig

PLANKTON_INCLUDE_HEADERS_SOURCE += $(shell ls ./src/include/plankton/**/*.hpp)

TEST_OBJECTS_SOURCE := $(shell ls ./src/tests/**/*.cpp)
TEST_HEADERS_SOURCE := $(shell ls ./src/tests/**/*.hpp)

ROOT_OBJECTS_SOURCE := $(shell ls ./src/*.cpp)

LINT_OBJECTS_SOURCE := $(ROOT_OBJECTS_SOURCE)
LINT_HEADERS_SOURCE := $(PLANKTON_INCLUDE_HEADERS_SOURCE)

DEBUG_LINT_STRING := linted
ifeq ($(DEBUG),true)
  DEBUG_LINT_STRING := debug.linted
endif

LINT_FILES := $(subst ./src,$(OBJECT_DIR),$(subst .hpp,.hpp.$(DEBUG_LINT_STRING),$(LINT_HEADERS_SOURCE)))
LINT_FILES += $(subst ./src,$(OBJECT_DIR),$(subst .cpp,.cpp.$(DEBUG_LINT_STRING),$(LINT_OBJECTS_SOURCE)))
TEST_LINT_FILES := $(subst ./src,$(OBJECT_DIR),$(subst .hpp,.hpp.$(DEBUG_LINT_STRING),$(TEST_HEADERS_SOURCE)))
TEST_LINT_FILES += $(subst ./src,$(OBJECT_DIR),$(subst .cpp,.cpp.$(DEBUG_LINT_STRING),$(TEST_OBJECTS_SOURCE)))

TEST_OBJECTS := $(subst ./src,$(OBJECT_DIR),$(subst .cpp,.o,$(TEST_OBJECTS_SOURCE)))
ROOT_OBJECTS := $(subst ./src,$(OBJECT_DIR),$(subst .cpp,.o,$(ROOT_OBJECTS_SOURCE)))

#Global arguments
CXXFLAGS += -Wall -Wextra -Werror -Wpedantic -std=c++23
CXXFLAGS += -fno-math-errno -flto=auto

ifndef ARCH
  CXXFLAGS += -march=native
else
  ifneq ($(ARCH),unset)
    CXXFLAGS += -march=$(ARCH)
  endif
endif

ifeq ($(USE_LLVM_CPP),true)
  CXXFLAGS += -stdlib=libc++
  LDFLAGS += -stdlib=libc++
endif


ifeq ($(DEBUG),true)
  CXXFLAGS += -DPLANKTON_DEBUG -g -Og -fno-omit-frame-pointer

  #Enable ASan and UBSan by default in debug mode if nothing incompatible is enabled
  ifeq (,$(filter true,$(CHECK_THREADS) $(CHECK_TYPES) $(CHECK_MEMORY)))
    ifndef CHECK_ADDRESS
      CHECK_ADDRESS := true
    endif
    ifndef CHECK_UNDEFINED
      CHECK_UNDEFINED := true
    endif
  endif
else
  CXXFLAGS += -O3
endif

ifneq ($(VALGRIND_SAFE),true)
  ifeq ($(CHECK_ADDRESS),true)
    CXXFLAGS += -fsanitize=address
  endif

  ifeq ($(CHECK_UNDEFINED),true)
    CXXFLAGS += -fsanitize=undefined
  endif

  ifeq ($(CHECK_THREADS),true)
    CXXFLAGS += -fsanitize=thread
  endif

  ifeq ($(CHECK_TYPES),true)
    CXXFLAGS += -fsanitize=type
  endif

  ifeq ($(CHECK_MEMORY),true)
    CXXFLAGS += -fsanitize=memory
  endif

  ifeq ($(CHECK_LEAKS),true)
    LDFLAGS += -fsanitize=leak
  endif
endif

#Client arguments
ifneq ($(USE_SYSTEM),true)
  PROJECT_ROOT := $(dir $(realpath $(firstword $(MAKEFILE_LIST))))
  CLIENT_PKG_CONF_ARGS := "--define-variable=planktonincludedir=$(PROJECT_ROOT)/src/include" \
                          "--with-path=$(PROJECT_ROOT)/data"
  CLIENT_PKG_CONF_FILE := data/plankton.pc
else
  CLIENT_PKG_CONF_FILE := plankton
endif

CLIENT_CXXFLAGS := $(CXXFLAGS) $(shell pkg-config $(CLIENT_PKG_CONF_ARGS) \
                                 --cflags $(CLIENT_PKG_CONF_FILE))
CLIENT_LDFLAGS := $(LDFLAGS) $(shell pkg-config $(CLIENT_PKG_CONF_ARGS) \
                               --libs $(CLIENT_PKG_CONF_FILE))

#Recipe-specific client arguments
MATHSTEST_EXTRA_LDFLAGS := -lm

#Helpers to run the compiler or extract the command, with synchronised output
SYNC_SCRIPT := python3 scripts/run-sync-output.py $(BUILD_DIR)/compiler-sync
EXTRACT_SCRIPT := python3 scripts/extract-command.py $(BUILD_DIR)
EXTRACT_INLINE := function inline() { if [[ "$(DUMMY)" != "true" ]]; then $(SYNC_SCRIPT) $$@; else $(EXTRACT_SCRIPT) $$@; fi }; inline
SYNC = @$(SYNC_SCRIPT)
EXTRACT_SYNC = @$(EXTRACT_INLINE)

# --------------------------------
# Client build recipes
# --------------------------------

$(BUILD_DIR)/mathsTest: $(TEST_OBJECTS) $(OBJECT_DIR)/mathsTest.o
	@mkdir -p "$(BUILD_DIR)"
	$(SYNC) $(CXX) -o "$(BUILD_DIR)/mathsTest" $(OBJECT_DIR)/mathsTest.o $(TEST_OBJECTS) $(CLIENT_CXXFLAGS) $(CLIENT_LDFLAGS) $(MATHSTEST_EXTRA_LDFLAGS)

#Recipe dependencies need to be mirrored in the corresponding lint targets
$(OBJECT_DIR)/tests/%.o: ./src/tests/%.cpp $(TEST_HEADERS_SOURCE) $(PLANKTON_INCLUDE_HEADERS_SOURCE)
	@mkdir -p "$$(dirname $@)"
	$(EXTRACT_SYNC) $(CXX) "$<" -c $(CLIENT_CXXFLAGS) -o "$@"
$(OBJECT_DIR)/%.o: ./src/%.cpp $(TEST_HEADERS_SOURCE) $(PLANKTON_INCLUDE_HEADERS_SOURCE)
	@mkdir -p "$(OBJECT_DIR)"
	$(EXTRACT_SYNC) $(CXX) "$<" -c $(CLIENT_CXXFLAGS) -o "$@"

# --------------------------------
# Shared linting recipes
# --------------------------------

$(BUILD_DIR)/compile_commands.json:
	@DUMMY="true" $(MAKE) $(ROOT_OBJECTS) $(TEST_OBJECTS)

#Recipes should only differ in dependencies
#include/% recipes are required, since headers can be linted individually
$(OBJECT_DIR)/include/%.$(DEBUG_LINT_STRING): ./src/include/% .clang-tidy $(PLANKTON_INCLUDE_HEADERS_SOURCE)
	$(SYNC) $(TIDY) --quiet -p "$(BUILD_DIR)" "$<"
	@mkdir -p "$$(dirname $@)"
	@touch "$@"
$(OBJECT_DIR)/tests/%.$(DEBUG_LINT_STRING): ./src/tests/% .clang-tidy $(TEST_HEADERS_SOURCE) $(PLANKTON_INCLUDE_HEADERS_SOURCE)
	$(SYNC) $(TIDY) --quiet -p "$(BUILD_DIR)" "$<"
	@mkdir -p "$$(dirname $@)"
	@touch "$@"
$(OBJECT_DIR)/%.$(DEBUG_LINT_STRING): ./src/% .clang-tidy $(TEST_HEADERS_SOURCE) $(PLANKTON_INCLUDE_HEADERS_SOURCE)
	$(SYNC) $(TIDY) --quiet -p "$(BUILD_DIR)" "$<"
	@mkdir -p "$$(dirname $@)"
	@touch "$@"


.PHONY: build tests all maths debug debug-all headers uninstall lint_compile_commands run_lint run_lint_tests lint lint-tests lint-all clean


# --------------------------------
# Client phony recipes
# --------------------------------

build: tests
tests: maths
all: build
maths: $(BUILD_DIR)/mathsTest
	@if [[ "$(DEBUG)" != "true" ]]; then \
	  strip --strip-unneeded "$<"; \
	fi
debug:
	@DEBUG="true" $(MAKE) --no-print-directory build
debug-all:
	@DEBUG="true" $(MAKE) --no-print-directory all


# --------------------------------
# Installer phony recipes
# --------------------------------

headers:
	@rm -rf "$(HEADER_DIR)/plankton"
	@mkdir -p "$(HEADER_DIR)"
	@cp -rv "src/include/plankton" "$(HEADER_DIR)/plankton"
	@mkdir -p "$(PKG_CONF_INSTALL_DIR)"
	install "data/plankton.pc" "$(PKG_CONF_INSTALL_DIR)/plankton.pc"
	sed -e "s|prefix=/usr/local|prefix=$(PREFIX_DIR)|" "data/plankton.pc" > "$(PKG_CONF_INSTALL_DIR)/plankton.pc"
uninstall:
	@rm -fv "$(INSTALL_DIR)/libplankton.so"*
	@rm -fv "$(PKG_CONF_INSTALL_DIR)/plankton.pc"
	@if [[ -d "$(HEADER_DIR)/plankton" ]]; then rm -rv "$(HEADER_DIR)/plankton"; fi


# --------------------------------
# Linting phony recipes
# --------------------------------

lint_compile_commands:
	@$(MAKE) -B --no-print-directory $(BUILD_DIR)/compile_commands.json
run_lint: $(LINT_FILES)
run_lint_tests: $(TEST_LINT_FILES)
lint: lint_compile_commands
	@$(MAKE) --no-print-directory run_lint
lint-tests: lint_compile_commands
	@$(MAKE) --no-print-directory run_lint_tests
lint-all: lint lint-tests

# --------------------------------
# Utility / support phony recipes
# --------------------------------

clean:
	@rm -rfv "$(BUILD_DIR)"
