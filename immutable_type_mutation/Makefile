# Makefile for test_dict_mutation C extension

PYTHON_DIR := ../../cpython

# Compiler and flags
CC = gcc
PYTHON_DIR := ../../cpython
CFLAGS = -shared -fPIC -I$(PYTHON_DIR)/Include -I$(PYTHON_DIR)/Include/cpython -I$(PYTHON_DIR)
TARGET = test_dict_mutation.so
SOURCE = test_dict_mutation.c

# Build the extension
$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

# Clean up
clean:
	rm -f $(TARGET)

# Test the extension
test: $(TARGET)
	$(PYTHON_DIR)/python test_study.py

# Show help
help:
	@echo "Available targets:"
	@echo "  make          - Build the extension"
	@echo "  make clean    - Remove built files"
	@echo "  make test     - Build and run tests"
	@echo "  make help     - Show this help"
	@echo "The variable PYTHON_DIR can be set to point to a Python source directory, default is ../../cpython"

.PHONY: clean test help