CC = gcc
CFLAGS = -Wall -O3
# Folder pentru executabil și obiecte
BIN_DIR = bin
# Folder unde sunt fișierele de intrare (.in)
TEST_DIR = tests
# Folder unde se vor scrie rezultatele (.out)
RESULT_DIR = results

TARGET = $(BIN_DIR)/vertex_cover

SRCS = main.c utils.c backtracking.c greedy.c approx.c
OBJS = $(patsubst %.c, $(BIN_DIR)/%.o, $(SRCS))

# --- REGULI DE COMPILARE ---

build: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/%.o: %.c | $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# --- REGULI PENTRU TESTE ---

# Această regulă creează folderul results, caută toate .in-urile și rulează programul
run_tests: build | $(RESULT_DIR)
	@echo "--------------------------------------------------"
	@echo "Se rulează testele din '$(TEST_DIR)'..."
	@echo "Rezultatele vor fi salvate în '$(RESULT_DIR)'"
	@echo "--------------------------------------------------"
	@for test_file in $(TEST_DIR)/*.in; do \
		test_name=$$(basename $$test_file .in); \
		echo "Procesare $$test_name ..."; \
		./$(TARGET) < $$test_file > $(RESULT_DIR)/$$test_name.out; \
	done
	@echo "--------------------------------------------------"
	@echo "Finalizat! Verifică folderul '$(RESULT_DIR)'."

$(RESULT_DIR):
	mkdir -p $(RESULT_DIR)

# --- CURĂȚENIE ---

clean:
	rm -rf $(BIN_DIR) $(RESULT_DIR)

.PHONY: build run_tests clean