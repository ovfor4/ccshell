CC ?= gcc
CXX ?= g++

SRC_DIR := engine
INCLUDE_DIR := engine
CCSHELL_INCLUDE_DIR := ../include
BUILD_DIR := build

DEPS_DIR := ../third_party
MAGIC_ENUM_DIR := $(DEPS_DIR)/magic_enum

TARGET := $(BUILD_DIR)/test_engine

WARNFLAGS := -Wall -Wextra -Werror

#   make                # release：-O3 + LTO
#   make DEBUG=1        # debug: -Og -g3 and no LTO
#   make STATIC=1       # static (maybe tricky)
DEBUG  ?= 0
LTO    ?= 1
STATIC ?= 0
TARGET_OS ?= $(shell uname -s)

ifeq ($(DEBUG),0)
    # release
    OPTFLAGS := -O3 -DNDEBUG
else
    # debug
    LTO := 0
    OPTFLAGS := -O0
    OPTFLAGS += -ggdb3 -fno-omit-frame-pointer -fno-inline -D_GLIBCXX_ASSERTIONS
endif

ifeq ($(MAKELEVEL),0)
	MAKEFLAGS += -j8
endif


ifeq ($(LTO),1)
    LTOFLAGS := -flto=auto
endif

ifeq ($(STATIC),1)
    ifeq ($(TARGET_OS),Linux)
        LDFLAGS += -static -static-libgcc -static-libstdc++
    else ifeq ($(TARGET_OS),Darwin)
        # empty
    else
        # empty
    endif
endif

ALL_CPPFLAGS := -I$(INCLUDE_DIR) -I$(CCSHELL_INCLUDE_DIR) -I$(MAGIC_ENUM_DIR)/include -MMD -MP $(CPPFLAGS)
ALL_CXXFLAGS := -std=c++23 $(WARNFLAGS) $(OPTFLAGS) $(LTOFLAGS) $(CXXFLAGS)
ALL_LDFLAGS  := $(OPTFLAGS) $(LTOFLAGS)


ALL_LDFLAGS += $(LDFLAGS) $(EXTRA_LDFLAGS)

SRCS := $(shell find $(SRC_DIR) -name '*.cc')
OBJS := $(SRCS:%=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)




$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(ALL_LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.cc.o: %.cc
	@mkdir -p $(dir $@)
	$(CXX) $(ALL_CPPFLAGS) $(ALL_CXXFLAGS) -c $< -o $@

-include $(DEPS)

.PHONY: all clean fresh

clean:
	rm -rf $(BUILD_DIR)

fresh:
	$(MAKE) clean
	$(MAKE) DEBUG=$(DEBUG) STATIC=$(STATIC)

all: $(TARGET)
