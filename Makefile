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
CALENDAR_OBJECTS := $(addprefix $(BUILD_DIR)/obj/src/,calendar.o crescent.o date_days.o days_date.o leap_year.o)
CLI_OBJECTS := $(filter-out $(CALENDAR_OBJECTS),$(OBJECTS))
STATIC_LIB := $(BUILD_DIR)/liblahzeh.a
SHARED_LIB := $(BUILD_DIR)/liblahzeh.so.1
TEST_OBJECT := $(BUILD_DIR)/obj/tests/calendar.o
DEPENDENCIES := $(OBJECTS:.o=.d) $(TEST_OBJECT:.o=.d)
RUNTIME_RESOURCES := res/config-startup-file $(wildcard res/events/*/*.xml res/languages/*/LC_MESSAGES/*.mo)

.PHONY: all clean test install lib install-lib

all: $(BUILD_DIR)/lahzeh

lib: $(STATIC_LIB) $(BUILD_DIR)/liblahzeh.so

$(CALENDAR_OBJECTS): override CFLAGS += -fPIC

$(STATIC_LIB): $(CALENDAR_OBJECTS)
	$(AR) rcs "$@" $^

$(SHARED_LIB): $(CALENDAR_OBJECTS) src/liblahzeh.map
	$(CC) $(CFLAGS) $(LDFLAGS) -shared -Wl,-soname,liblahzeh.so.1 \
	    -Wl,--version-script=src/liblahzeh.map -o "$@" $(CALENDAR_OBJECTS) $(LDLIBS)

$(BUILD_DIR)/liblahzeh.so: $(SHARED_LIB)
	ln -sf liblahzeh.so.1 "$@"

install-lib: lib
	install -Dm644 src/liblahzeh.h "$(DESTDIR)$(PREFIX)/include/liblahzeh.h"
	install -Dm644 "$(STATIC_LIB)" "$(DESTDIR)$(PREFIX)/lib/liblahzeh.a"
	install -Dm755 "$(SHARED_LIB)" "$(DESTDIR)$(PREFIX)/lib/liblahzeh.so.1"
	ln -sf liblahzeh.so.1 "$(DESTDIR)$(PREFIX)/lib/liblahzeh.so"

$(BUILD_DIR)/lahzeh: $(CLI_OBJECTS) $(STATIC_LIB)
	$(CC) $(CFLAGS) $(LDFLAGS) -o "$@" $^ $(LDLIBS)

$(BUILD_DIR)/calendar-test: $(TEST_OBJECT) $(STATIC_LIB)
	$(CC) $(CFLAGS) $(LDFLAGS) -o "$@" $^ $(LDLIBS)

$(BUILD_DIR)/obj/%.o: %.c Makefile
	mkdir -p "$(@D)"
	$(CC) $(CPPFLAGS) $(CSTD) -Isrc $(CFLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/library-test: tests/library.c src/liblahzeh.h $(BUILD_DIR)/liblahzeh.so
	$(CC) $(CPPFLAGS) $(CSTD) -Isrc $(CFLAGS) $(LDFLAGS) -o "$@" $< \
	    -L"$(BUILD_DIR)" -llahzeh -Wl,-rpath,'$$ORIGIN' $(LDLIBS)

test: all $(BUILD_DIR)/calendar-test $(BUILD_DIR)/library-test
	"$(BUILD_DIR)/library-test"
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
	$(RM) -- "$(BUILD_DIR)/library-test" "$(STATIC_LIB)" "$(SHARED_LIB)" "$(BUILD_DIR)/liblahzeh.so" "$(BUILD_DIR)/lahzeh" "$(BUILD_DIR)/calendar-test" $(OBJECTS) $(TEST_OBJECT) $(DEPENDENCIES)

-include $(DEPENDENCIES)
