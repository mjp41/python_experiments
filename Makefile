# Makefile for test_dict_mutation C extension

# Compiler and flags
CC = gcc
CFLAGS = -shared -fPIC -I./Include -I./Include/cpython -I.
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
	./python test_study.py

# Show help
help:
	@echo "Available targets:"
	@echo "  make          - Build the extension"
	@echo "  make clean    - Remove built files"
	@echo "  make test     - Build and run tests"
	@echo "  make help     - Show this help"

.PHONY: clean test help