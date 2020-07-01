.DEFAULT_GOAL := all
.DELETE_ON_ERROR:

CC ?= cc
CSTD ?= -std=gnu17
BUILD_TYPE ?= release
BUILD_DIR ?= $(if $(filter debug,$(BUILD_TYPE)),bin/debug,bin)

ifeq ($(BUILD_TYPE),debug)
CFLAGS ?= -Og -g3 -Wall -Wextra
else
CFLAGS ?= -O2 -Wall -Wextra
endif

SOURCES := $(wildcard src/*.c)
OBJECTS := $(SOURCES:%.c=$(BUILD_DIR)/obj/%.o)
DEPENDENCIES := $(OBJECTS:.o=.d)

.PHONY: all clean

all: $(BUILD_DIR)/lahzeh

$(BUILD_DIR)/lahzeh: $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o "$@" $^ $(LDLIBS)

$(BUILD_DIR)/obj/%.o: %.c Makefile
	mkdir -p "$(@D)"
	$(CC) $(CPPFLAGS) $(CSTD) -Isrc $(CFLAGS) -MMD -MP -c "$<" -o "$@"

clean:
	$(RM) -- "$(BUILD_DIR)/lahzeh" $(OBJECTS) $(DEPENDENCIES)

-include $(DEPENDENCIES)
