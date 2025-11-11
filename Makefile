# Hardware Monitor Makefile
# Convenience wrapper around CMake

.PHONY: all build clean run install deps imgui help test debug release

# Default target
all: build

# Build the project
build:
	@echo "Building Hardware Monitor..."
	@mkdir -p build
	@cd build && cmake .. && $(MAKE) -j$$(nproc)
	@echo "Build complete! Executable: ./build/HardwareMonitor"

# Clean build directory
clean:
	@echo "Cleaning build directory..."
	@rm -rf build
	@echo "Clean complete"

# Run the application
run: build
	@echo "Starting Hardware Monitor..."
	@./build/HardwareMonitor

# Clean build and run
rebuild: clean build run

# Install system dependencies
deps:
	@echo "Installing dependencies..."
	@./install.sh

# Download ImGui if not present
imgui:
	@if [ ! -d "imgui" ]; then \
		echo "Downloading ImGui..."; \
		git clone --depth 1 https://github.com/ocornut/imgui.git; \
		echo "ImGui downloaded"; \
	else \
		echo "ImGui already exists"; \
	fi

# Full setup (deps + imgui + build)
install: deps imgui build
	@echo "Installation complete!"

# Run with logging
log: build
	@echo "Running with logging..."
	@./build/HardwareMonitor 2>&1 | tee hardware_monitor_$$(date +%Y%m%d_%H%M%S).log

# Run tests (placeholder for future test suite)
test: build
	@echo "Running tests..."
	@echo "No tests implemented yet"

# Debug build
debug:
	@echo "Building in debug mode..."
	@mkdir -p build
	@cd build && cmake -DCMAKE_BUILD_TYPE=Debug .. && $(MAKE) -j$$(nproc)
	@echo "Debug build complete"

# Release build
release:
	@echo "Building in release mode..."
	@mkdir -p build
	@cd build && cmake -DCMAKE_BUILD_TYPE=Release .. && $(MAKE) -j$$(nproc)
	@echo "Release build complete"

# Run with GDB
gdb: debug
	@echo "Running with GDB..."
	@gdb ./build/HardwareMonitor

# Run with valgrind
valgrind: debug
	@echo "Running with valgrind..."
	@valgrind --leak-check=full --show-leak-kinds=all ./build/HardwareMonitor

# Display help
help:
	@echo "Hardware Monitor Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  make              - Build the project (default)"
	@echo "  make build        - Build the project"
	@echo "  make clean        - Remove build directory"
	@echo "  make run          - Build and run"
	@echo "  make rebuild      - Clean, build, and run"
	@echo "  make deps         - Install system dependencies"
	@echo "  make imgui        - Download ImGui"
	@echo "  make install      - Full setup (deps + imgui + build)"
	@echo "  make log          - Run with logging"
	@echo "  make debug        - Build in debug mode"
	@echo "  make release      - Build in release mode"
	@echo "  make gdb          - Run with GDB debugger"
	@echo "  make valgrind     - Run with valgrind"
	@echo "  make help         - Show this help message"
	@echo ""
	@echo "Quick start:"
	@echo "  make install      # First time setup"
	@echo "  make run          # Build and run"
	@echo ""