CC                 := gcc
CMOCK_DIR          := /cmock
UNITY_DIR          := $(CMOCK_DIR)/vendor/unity
COVERAGE_THRESHOLD ?= 90
 
SRC            := /src
HW_DEP_DIR     := $(SRC)/embedded
HW_INDEP_DIR   := $(SRC)/application
TEST_DIR       := $(SRC)/test
CMOCK_CONFIG   := $(TEST_DIR)/cmock_config.yml

BUILD_DIR      := $(SRC)/test_files
MOCK_DIR       := $(BUILD_DIR)/mocks
RUNNER_DIR     := $(BUILD_DIR)/src
BIN_DIR        := $(BUILD_DIR)/bin
RESULTS_DIR    := $(BUILD_DIR)/results
COVERAGE_DIR   := $(TEST_DIR)/coverage
 
TEST_SRCS       := $(shell find $(TEST_DIR) -name '*.c')
TEST_NAMES      := $(basename $(notdir $(TEST_SRCS)))
HEADERS_TO_MOCK := $(shell find $(HW_DEP_DIR) -maxdepth 1 -name '*.h')
APP_SRCS        := $(shell find $(HW_INDEP_DIR) -name '*.c')
 
MOCK_SRCS  := $(addprefix $(MOCK_DIR)/mock_,$(notdir $(HEADERS_TO_MOCK:.h=.c)))
MOCK_STAMP := $(MOCK_DIR)/.generated
 
RUNNERS := $(addprefix $(RUNNER_DIR)/,$(addsuffix _Runner.c,$(TEST_NAMES)))
BINS    := $(addprefix $(BIN_DIR)/,$(addsuffix .out,$(TEST_NAMES)))
RESULTS := $(addprefix $(RESULTS_DIR)/,$(addsuffix .testpass,$(TEST_NAMES)))
 
HEADERS_TO_MOCK_DIRS := $(shell find $(HW_DEP_DIR) -type d)
APP_SRCS_DIRS := $(shell find $(HW_INDEP_DIR) -type d)

INCLUDES := -I$(UNITY_DIR)/src \
            -I$(CMOCK_DIR)/src \
            $(addprefix -I,$(APP_SRCS_DIRS)) \
            $(addprefix -I,$(HEADERS_TO_MOCK_DIRS)) \
            -I$(MOCK_DIR) \
            -I$(SRC)
 
CFLAGS := -Wall -O0 -std=c11 -g --coverage $(INCLUDES)
LDFLAGS := -latomic -lm
 

GREEN  := \033[0;32m
YELLOW := \033[0;33m
RED    := \033[0;31m
NC     := \033[0m
 
.PHONY: all mock test full clean
# keep runners and binaries (make would otherwise delete them as intermediates)
.SECONDARY:
 
all: full
 
mock: $(MOCK_STAMP)
 
$(MOCK_STAMP): $(HEADERS_TO_MOCK)
	@printf "$(YELLOW)GENERATING MOCKS$(NC)\n"
	@mkdir -p $(MOCK_DIR)
	@ruby $(CMOCK_DIR)/lib/cmock.rb -o $(CMOCK_CONFIG) $(HEADERS_TO_MOCK)
	@cp $(UNITY_DIR)/src/unity.h $(MOCK_DIR)/unity.h
	@cp $(UNITY_DIR)/src/unity_internals.h $(MOCK_DIR)/unity_internals.h
	@touch $@
 

$(MOCK_SRCS): $(MOCK_STAMP) # if mocks are not present

$(RUNNER_DIR)/%_Runner.c: $(TEST_DIR)/%.c
	@mkdir -p $(@D)
	@ruby $(UNITY_DIR)/auto/generate_test_runner.rb $< $@
 
$(BIN_DIR)/%.out: $(RUNNER_DIR)/%_Runner.c $(TEST_DIR)/%.c $(MOCK_SRCS) $(APP_SRCS)
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) \
		$(UNITY_DIR)/src/unity.c $(CMOCK_DIR)/src/cmock.c \
		$(MOCK_SRCS) $(APP_SRCS) $(TEST_DIR)/$*.c $< -o $@ $(LDFLAGS)
 
$(RESULTS_DIR)/%.testpass: $(BIN_DIR)/%.out
	@printf "$(YELLOW)PASS$(NC)\n"
	@mkdir -p $(@D)
	@rm -f $@ $(RESULTS_DIR)/$*.testfail
	@$< > $(RESULTS_DIR)/$*.tmp 2>&1 \
		&& mv $(RESULTS_DIR)/$*.tmp $@ \
		|| mv $(RESULTS_DIR)/$*.tmp $(RESULTS_DIR)/$*.testfail
 
test: $(RESULTS)
	@printf "$(YELLOW)RESULTS$(NC)\n"
	@ruby $(UNITY_DIR)/auto/unity_test_summary.rb $(RESULTS_DIR)/
	@if ls $(RESULTS_DIR)/*.testfail >/dev/null 2>&1; then \
		printf "$(RED)TESTS FAILED$(NC)\n"; \
		exit 1; \
	fi
 
coverage: test
	@rm -rf "$(COVERAGE_DIR)/"

	@printf "$(YELLOW)GENERATING COVERAGE REPORT$(NC)\n"
	@mkdir -p $(COVERAGE_DIR)

	@lcov --capture \
		--directory $(BIN_DIR) \
		--base-directory $(BIN_DIR) \
		--output-file $(COVERAGE_DIR)/all.info \
		--ignore-errors mismatch

	@lcov --extract $(COVERAGE_DIR)/all.info \
		"$(HW_INDEP_DIR)/*" \
		--output-file $(COVERAGE_DIR)/app.info

	@genhtml $(COVERAGE_DIR)/app.info \
		--output-directory $(COVERAGE_DIR)/html \
		--title "HW-independent logic tests"

	@coverage=$$(lcov --summary $(COVERAGE_DIR)/app.info 2>&1 | \
		awk '/^ *lines/ {gsub("%", "", $$2); print $$2}'); \
	rm -rf $(BIN_DIR); \
	rm -rf $(RESULTS_DIR); \
	printf "$(YELLOW)Report: $(COVERAGE_DIR)/html/index.html\n"; \
	if [ -z "$$coverage" ]; then \
		printf "$(RED)Could not read coverage summary$(NC)\n"; \
		exit 1; \
	fi; \
	if awk -v c="$$coverage" -v t="$(COVERAGE_THRESHOLD)" 'BEGIN { exit !(c >= t) }'; then \
		printf "$(GREEN)SATISFIED: coverage $$coverage%% >= $(COVERAGE_THRESHOLD)%%$(NC)\n"; \
	else \
		printf "$(RED)NOT SATISFIED: coverage $$coverage%% < $(COVERAGE_THRESHOLD)%%$(NC)\n"; \
		exit 1; \
	fi

full: coverage
	@printf "$(YELLOW)CLEANING$(NC)\n"
	@rm -rf $(BUILD_DIR) $(COVERAGE_DIR)

clean:
	@printf "$(YELLOW)CLEANING$(NC)\n"
	@rm -rf $(BUILD_DIR) $(COVERAGE_DIR)
