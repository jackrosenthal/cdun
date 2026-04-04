PORT ?= unix
include ports/$(PORT)/port.mk

COMMON_SRCS = main.c \
              dun_str_common.c \
              dun_pack_dict.c \
              dun_data.c \
              dun_rng.c \
              dun_state.c \
              dun_obj.c \
              dun_room.c \
              dun_move.c \
              dun_verbs.c \
              dun_parse.c \
              dun_unix.c \
              dun_dos.c

SRCS = $(COMMON_SRCS) $(PORT_SRCS)

COMMON_HDRS = dun_types.h dun_str.h dun_pack.h dun_port.h dun_data.h dun_rng.h \
              dun_state.h dun_obj.h dun_room.h dun_move.h dun_verbs.h \
              dun_parse.h dun_unix.h dun_dos.h dun_wizard.h

HDRS = $(COMMON_HDRS) $(PORT_HDRS)

TARGET = dunnet$(TARGET_EXT)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

# --- Test infrastructure ---

CASES    = $(wildcard tests/*.case)
LISP_OUT = $(CASES:.case=.lisp.out)
C_OUT    = $(CASES:.case=.c.out)
DIFFS    = $(CASES:.case=.diff)

TEST_ENV = DUNNET_SEED=1 DUNNET_TIME=12:00:00

.SECONDARY: $(LISP_OUT) $(C_OUT)

tests/%.lisp.out: tests/%.case dunnet.el
	grep -v '^[[:space:]]*#' $< | grep -v '^[[:space:]]*$$' | \
	    $(TEST_ENV) emacs --batch -l dunnet.el -f dunnet > $@ 2>/dev/null

tests/%.c.out: tests/%.case $(TARGET)
	grep -v '^[[:space:]]*#' $< | grep -v '^[[:space:]]*$$' | \
	    $(TEST_ENV) ./$(TARGET) > $@ 2>/dev/null

tests/%.diff: tests/%.lisp.out tests/%.c.out
	diff -u $^ > $@ || true

.PHONY: test
test: $(DIFFS)
	@fail=0; \
	for f in $(DIFFS); do \
	    if [ -s $$f ]; then \
	        echo "FAIL: $$f"; \
	        cat $$f; \
	        fail=1; \
	    fi; \
	done; \
	if [ $$fail -eq 0 ]; then echo "All tests passed."; fi; \
	exit $$fail

# --- Coverage ---

dunnet-cov: $(SRCS) $(HDRS)
	clang -ansi -pedantic -Wall -O0 -I. \
	    -fprofile-instr-generate -fcoverage-mapping \
	    -o dunnet-cov $(SRCS)

tests/%.cov.out: tests/%.case dunnet-cov
	grep -v '^[[:space:]]*#' $< | grep -v '^[[:space:]]*$$' | \
	    LLVM_PROFILE_FILE=tests/$*.profraw $(TEST_ENV) ./dunnet-cov > $@ 2>/dev/null

coverage.profdata: $(CASES:.case=.cov.out)
	llvm-profdata merge -sparse $(CASES:.case=.profraw) -o coverage.profdata

.PHONY: coverage
coverage: coverage.profdata
	llvm-cov show ./dunnet-cov -instr-profile=coverage.profdata \
	    -format=html -output-dir=coverage
	@echo "Coverage report: coverage/index.html"

clean:
	rm -f dunnet$(TARGET_EXT) dunnet-cov *.o coverage.profdata
	rm -f tests/*.lisp.out tests/*.c.out tests/*.diff tests/*.cov.out tests/*.profraw
	rm -rf coverage

.PHONY: clean
