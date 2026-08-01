.DEFAULT_GOAL := all
.DELETE_ON_ERROR:

CC ?= cc
PYTHON ?= python3
CSTD ?= -std=gnu17
BUILD_TYPE ?= release
BUILD_DIR ?= $(if $(filter debug,$(BUILD_TYPE)),bin/debug,bin)
PREFIX ?= /usr/local
DESTDIR ?=

ifeq ($(BUILD_TYPE),debug)
CFLAGS ?= -Og -g3 -Wall -Wextra
else
CFLAGS ?= -O2 -Wall -Wextra
endif

SOURCES := $(wildcard src/*.c)
OBJECTS := $(SOURCES:%.c=$(BUILD_DIR)/obj/%.o)
CALENDAR_OBJECTS := $(addprefix $(BUILD_DIR)/obj/src/,crescent.o date.o date_days.o days_date.o leap_year.o)
TEST_OBJECT := $(BUILD_DIR)/obj/tests/calendar.o
DEPENDENCIES := $(OBJECTS:.o=.d) $(TEST_OBJECT:.o=.d)
RUNTIME_RESOURCES := res/config-startup-file $(wildcard res/events/*/*.xml res/languages/*/LC_MESSAGES/*.mo)

.PHONY: all clean test install

all: $(BUILD_DIR)/lahzeh

$(BUILD_DIR)/lahzeh: $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o "$@" $^ $(LDLIBS)

$(BUILD_DIR)/calendar-test: $(TEST_OBJECT) $(CALENDAR_OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o "$@" $^ $(LDLIBS)

$(BUILD_DIR)/obj/%.o: %.c Makefile
	mkdir -p "$(@D)"
	$(CC) $(CPPFLAGS) $(CSTD) -Isrc $(CFLAGS) -MMD -MP -c "$<" -o "$@"

test: all $(BUILD_DIR)/calendar-test
	"$(BUILD_DIR)/calendar-test"
	$(PYTHON) tests/test_calendar.py "$(BUILD_DIR)/lahzeh"

install: all
	@set -eu; \
	prefix="$(DESTDIR)$(PREFIX)"; \
	bundle="$$prefix/lib/lahzeh"; \
	launcher="$$prefix/bin/lahzeh"; \
	target="../lib/lahzeh/AppRun"; \
	if [ -e "$$launcher" ] || [ -L "$$launcher" ]; then \
	    if [ ! -L "$$launcher" ] || [ "$$(readlink -- "$$launcher")" != "$$target" ]; then \
	        printf 'Cannot install Lahzeh over an existing entry at %s.\n' "$$launcher" >&2; \
	        exit 1; \
	    fi; \
	fi; \
	install -Dm755 -- AppRun "$$bundle/AppRun"; \
	install -Dm755 -- "$(BUILD_DIR)/lahzeh" "$$bundle/bin/lahzeh"; \
	for resource in $(RUNTIME_RESOURCES) COPYING LICENSE; do \
	    install -Dm644 -- "$$resource" "$$bundle/$$resource"; \
	done; \
	mkdir -p -- "$$prefix/bin"; \
	if [ ! -L "$$launcher" ]; then \
	    ln -sT -- "$$target" "$$launcher"; \
	fi

clean:
	$(RM) -- "$(BUILD_DIR)/lahzeh" "$(BUILD_DIR)/calendar-test" $(OBJECTS) $(TEST_OBJECT) $(DEPENDENCIES)

-include $(DEPENDENCIES)
