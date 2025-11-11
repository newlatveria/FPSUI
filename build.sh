#!/bin/bash

# Hardware Monitor - Build Script
# This script sets up the project structure and builds the application

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored messages
print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Function to check if a command exists
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# Function to check dependencies
check_dependencies() {
    print_info "Checking dependencies..."
    
    local missing_deps=()
    
    # Check build tools
    if ! command_exists cmake; then
        missing_deps+=("cmake")
    fi
    
    if ! command_exists g++; then
        missing_deps+=("g++")
    fi
    
    if ! command_exists pkg-config; then
        missing_deps+=("pkg-config")
    fi
    
    # Check libraries
    if ! pkg-config --exists glfw3; then
        missing_deps+=("libglfw3-dev")
    fi
    
    if ! pkg-config --exists glew; then
        missing_deps+=("libglew-dev")
    fi
    
    # Check monitoring tools
    if ! command_exists sensors; then
        print_warning "lm-sensors not found. Temperature monitoring may not work."
    fi
    
    if ! command_exists iostat; then
        print_warning "sysstat not found. Disk I/O monitoring may not work."
    fi
    
    if ! command_exists curl; then
        print_warning "curl not found. Web browser will not work."
    fi
    
    if [ ${#missing_deps[@]} -gt 0 ]; then
        print_error "Missing required dependencies: ${missing_deps[*]}"
        echo ""
        print_info "To install on Ubuntu/Debian:"
        echo "  sudo apt-get install build-essential cmake pkg-config libglfw3-dev libglew-dev libglm-dev lm-sensors sysstat curl"
        echo ""
        print_info "To install on Arch Linux:"
        echo "  sudo pacman -S base-devel cmake glfw-x11 glew glm lm-sensors sysstat curl"
        echo ""
        exit 1
    fi
    
    print_success "All required dependencies are installed"
}

# Function to setup ImGui
setup_imgui() {
    print_info "Setting up ImGui..."
    
    if [ -d "imgui" ]; then
        print_warning "ImGui directory already exists, skipping download"
        return
    fi
    
    if command_exists git; then
        print_info "Cloning ImGui from GitHub..."
        git clone --depth 1 https://github.com/ocornut/imgui.git
        print_success "ImGui cloned successfully"
    else
        print_error "Git not found. Please install git or manually download ImGui."
        print_info "Manual download instructions:"
        echo "  1. Download: https://github.com/ocornut/imgui/archive/refs/heads/master.zip"
        echo "  2. Extract to ./imgui/"
        exit 1
    fi
}

# Function to verify source files
verify_sources() {
    print_info "Verifying source files..."
    
    local required_files=(
        "main.cpp"
        "HardwareMonitor.h" "HardwareMonitor.cpp"
        "Camera.h" "Camera.cpp"
        "Browser.h" "Browser.cpp"
        "Settings.h" "Settings.cpp"
        "Renderer.h" "Renderer.cpp"
        "UI.h" "UI.cpp"
        "CMakeLists.txt"
    )
    
    local missing_files=()
    
    for file in "${required_files[@]}"; do
        if [ ! -f "$file" ]; then
            missing_files+=("$file")
        fi
    done
    
    if [ ${#missing_files[@]} -gt 0 ]; then
        print_error "Missing source files:"
        for file in "${missing_files[@]}"; do
            echo "  - $file"
        done
        exit 1
    fi
    
    print_success "All source files present"
}

# Function to build the project
build_project() {
    print_info "Building project..."
    
    # Create build directory
    if [ -d "build" ]; then
        print_warning "Build directory exists, cleaning..."
        rm -rf build
    fi
    
    mkdir build
    cd build
    
    # Run CMake
    print_info "Running CMake..."
    cmake .. || {
        print_error "CMake configuration failed"
        exit 1
    }
    
    # Build
    print_info "Compiling (using $(nproc) cores)..."
    make -j$(nproc) || {
        print_error "Build failed"
        exit 1
    }
    
    cd ..
    print_success "Build completed successfully"
}

# Function to display usage
usage() {
    cat << EOF
Hardware Monitor - Build Script

Usage: $0 [OPTIONS]

OPTIONS:
    -h, --help          Show this help message
    -c, --clean         Clean build directory before building
    -r, --run           Run the application after building
    -d, --deps-only     Only check dependencies, don't build
    --skip-imgui        Skip ImGui setup (use if already installed)

Examples:
    $0                  # Normal build
    $0 -c -r            # Clean build and run
    $0 -d               # Only check dependencies

EOF
}

# Parse command line arguments
CLEAN_BUILD=false
RUN_AFTER_BUILD=false
DEPS_ONLY=false
SKIP_IMGUI=false

while [[ $# -gt 0 ]]; do
    case $1 in
        -h|--help)
            usage
            exit 0
            ;;
        -c|--clean)
            CLEAN_BUILD=true
            shift
            ;;
        -r|--run)
            RUN_AFTER_BUILD=true
            shift
            ;;
        -d|--deps-only)
            DEPS_ONLY=true
            shift
            ;;
        --skip-imgui)
            SKIP_IMGUI=true
            shift
            ;;
        *)
            print_error "Unknown option: $1"
            usage
            exit 1
            ;;
    esac
done

# Main script execution
main() {
    echo ""
    print_info "Hardware Monitor - Build Script"
    echo ""
    
    # Check dependencies
    check_dependencies
    
    if [ "$DEPS_ONLY" = true ]; then
        print_success "Dependency check complete"
        exit 0
    fi
    
    # Verify source files
    verify_sources
    
    # Setup ImGui
    if [ "$SKIP_IMGUI" = false ]; then
        setup_imgui
    else
        print_info "Skipping ImGui setup"
    fi
    
    # Clean if requested
    if [ "$CLEAN_BUILD" = true ]; then
        print_info "Cleaning previous build..."
        rm -rf build
    fi
    
    # Build the project
    build_project
    
    # Display success message
    echo ""
    print_success "=========================================="
    print_success "Build completed successfully!"
    print_success "=========================================="
    echo ""
    print_info "Executable location: ./build/HardwareMonitor"
    echo ""
    
    # Run if requested
    if [ "$RUN_AFTER_BUILD" = true ]; then
        print_info "Starting Hardware Monitor..."
        echo ""
        ./build/HardwareMonitor
    else
        print_info "To run the application:"
        echo "  ./build/HardwareMonitor"
        echo ""
        print_info "Or use:"
        echo "  $0 -r"
    fi
}

# Run main function
main