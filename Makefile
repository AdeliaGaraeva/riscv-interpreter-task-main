INTERPRETER ?= ERROR_NO_INTERPRETER

# Compiler and flags
CC = riscv64-unknown-elf-gcc
AS = riscv64-unknown-elf-as
ASFLAGS = -mabi=ilp32 -march=rv32i
CFLAGS =  -mabi=ilp32 -std=c99
LDFLAGS = -mabi=ilp32 -nostartfiles -nostdlib

# Add special flag while compiling dirs: -march=
SRC_DIRS =  echo  exit_code_argv rv32i rv32im rv32imf rv32imf_zbb algo   rec
DIR_FLAGS = rv32i rv32i          rv32i rv32im rv32imf rv32imf_zbb rv32im rv32i

# Create mapping from parallel arrays
$(foreach i,1 2 3 4 5 6 7 8 9,\
    $(eval $(word $(i),$(SRC_DIRS))_FLAGS = $(word $(i),$(DIR_FLAGS))))

# Function to get directory-specific flags
get_dir_flags = $(if $($(1)_FLAGS),$($(1)_FLAGS),$(BASE_CFLAGS))

OBJ_DIR = obj
BIN_DIR = bin

# Source files
C_SOURCES = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
ASM_SOURCES = api.s
RUNNER_SCRIPTS = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/runner.sh))

# Object files
ASM_OBJECTS = $(ASM_SOURCES:%.s=$(OBJ_DIR)/%.o)
C_OBJECTS = $(C_SOURCES:%.c=$(OBJ_DIR)/%.o)

# Target executables (one per C file, same name as C file)
TARGETS = $(foreach src,$(C_SOURCES),$(BIN_DIR)/$(basename $(src)))
RUNNER_TARGETS = $(RUNNER_SCRIPTS:%=${BIN_DIR}/%)

# Default target - build all tests
all: $(TARGETS) $(RUNNER_TARGETS)

# Copy runner.sh files to corresponding bin/ directories
$(BIN_DIR)/%/runner.sh: %/runner.sh | $(BIN_DIR)
	@mkdir -p $(dir $@)
	cp $< $@
	chmod +x $@

# Create each ELF executable from its C file + api.o
$(BIN_DIR)/%: $(OBJ_DIR)/%.o $(ASM_OBJECTS) | $(BIN_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -march=rv32i -o $@ $^

# Alternative pattern for C files in subdirectories
$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(eval DIR_NAME := $(firstword $(subst /, ,$<)))
	$(CC) $(CFLAGS) -march=$(call get_dir_flags,$(DIR_NAME)) -c -o $@ $<

# Assemble API file
$(OBJ_DIR)/%.o: %.s | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# Create directories
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Clean build artifacts
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Run all tests
test: all
	@echo "Running tests..."
	@interpreter_absolute=$$(realpath -- "$(INTERPRETER)") || exit 1; \
	is_failed=0; \
	for c_src in $(C_SOURCES); do \
		test_name=$$(basename $${c_src%.c}); \
		test_dir=$$(dirname $$c_src); \
		test_exe=$(BIN_DIR)/$${c_src%.c}; \
		test_runner=$(BIN_DIR)/$$test_dir/runner.sh; \
		echo "--- $$test_name ---"; \
		if [ -f "$$test_runner" ]; then \
			(cd $$(dirname $$test_runner) && ./$$(basename $$test_runner) "$$interpreter_absolute"); \
		else \
			"$$interpreter_absolute" "$$test_exe"; \
		fi; \
		if [ $$? -ne 0 ]; then \
			echo "FAIL: $$test_name"; \
			is_failed=1; \
		else \
			echo "PASS: $$test_name"; \
		fi; \
		echo ""; \
	done; \
	if [ "$$is_failed" -ne 0 ]; then \
		echo "Some tests failed..."; \
		exit 1; \
	fi; \
	echo "All tests passed!!!"

debug-flags:
	@echo "Directory flags configuration:"
	@for i in 1 2 3 4 5 6 7; do \
		dir=$$(echo $(SRC_DIRS) | cut -d' ' -f$$i); \
		flags=$$(echo $(DIR_FLAGS) | cut -d' ' -f$$i); \
		echo "$$dir: $$flags"; \
	done

# Run specific test
run-%: $(BIN_DIR)/%
	@echo "Running $<"
	@$<

# List all available tests
list:
	@echo "Available tests:"
	@for test in $(TARGETS); do \
		echo "  $$(basename $$test)"; \
	done

# Phony targets
.PHONY: all clean test list run-%
