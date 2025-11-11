#!/bin/bash

# Hardware Monitor - Run Script
# Convenient wrapper for running the application with various options

set -e

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Check if build exists
check_build() {
    if [ ! -f "build/HardwareMonitor" ]; then
        print_error "Application not built yet"
        echo ""
        print_info "Please build first:"
        echo "  ./build.sh"
        echo ""
        exit 1
    fi
}

# Display system info before running
show_system_info() {
    print_info "System Information:"
    echo ""
    
    # OS Info
    if [ -f /etc/os-release ]; then
        . /etc/os-release
        echo "  OS: $PRETTY_NAME"
    fi
    
    # CPU Info
    if [ -f /proc/cpuinfo ]; then
        CPU_MODEL=$(grep -m1 "model name" /proc/cpuinfo | cut -d':' -f2 | xargs)
        CPU_CORES=$(nproc)
        echo "  CPU: $CPU_MODEL ($CPU_CORES cores)"
    fi
    
    # Memory Info
    if [ -f /proc/meminfo ]; then
        MEM_TOTAL=$(grep "MemTotal" /proc/meminfo | awk '{printf "%.1f GB", $2/1024/1024}')
        echo "  Memory: $MEM_TOTAL"
    fi
    
    # GPU Info
    if command -v nvidia-smi >/dev/null 2>&1; then
        GPU_NAME=$(nvidia-smi --query-gpu=name --format=csv,noheader 2>/dev/null | head -1)
        if [ -n "$GPU_NAME" ]; then
            echo "  GPU: $GPU_NAME"
        fi
    elif command -v lspci >/dev/null 2>&1; then
        GPU_INFO=$(lspci | grep -i "vga\|3d\|display" | head -1 | cut -d':' -f3 | xargs)
        if [ -n "$GPU_INFO" ]; then
            echo "  GPU: $GPU_INFO"
        fi
    fi
    
    # OpenGL Info
    if command -v glxinfo >/dev/null 2>&1; then
        GL_VERSION=$(glxinfo 2>/dev/null | grep "OpenGL version" | cut -d':' -f2 | xargs)
        if [ -n "$GL_VERSION" ]; then
            echo "  OpenGL: $GL_VERSION"
        fi
    fi
    
    echo ""
}

# Check for potential issues
check_issues() {
    local issues_found=false
    
    # Check for sensors
    if ! command -v sensors >/dev/null 2>&1; then
        print_error "lm-sensors not installed - Temperature monitoring will not work"
        issues_found=true
    fi
    
    # Check for iostat
    if ! command -v iostat >/dev/null 2>&1; then
        print_error "sysstat not installed - Disk I/O monitoring will not work"
        issues_found=true
    fi
    
    # Check for curl
    if ! command -v curl >/dev/null 2>&1; then
        print_error "curl not installed - Web browser will not work"
        issues_found=true
    fi
    
    if [ "$issues_found" = true ]; then
        echo ""
        print_info "Run './install.sh' to install missing dependencies"
        echo ""
        
        read -p "Continue anyway? (y/n): " -n 1 -r
        echo ""
        if [[ ! $REPLY =~ ^[Yy]$ ]]; then
            exit 0
        fi
    fi
}

# Monitor log output
run_with_logging() {
    local log_file="hardware_monitor_$(date +%Y%m%d_%H%M%S).log"
    
    print_info "Logging output to: $log_file"
    echo ""
    
    ./build/HardwareMonitor 2>&1 | tee "$log_file"
    
    echo ""
    print_success "Log saved to: $log_file"
}

# Run with performance monitoring
run_with_perf() {
    if ! command -v perf >/dev/null 2>&1; then
        print_error "perf not installed"
        print_info "Install with: sudo apt-get install linux-tools-common"
        exit 1
    fi
    
    print_info "Running with performance monitoring..."
    echo ""
    
    perf stat ./build/HardwareMonitor
}

# Run with gdb debugger
run_with_debugger() {
    if ! command -v gdb >/dev/null 2>&1; then
        print_error "gdb not installed"
        print_info "Install with: sudo apt-get install gdb"
        exit 1
    fi
    
    print_info "Running with gdb debugger..."
    echo ""
    print_info "Useful gdb commands:"
    echo "  run      - Start the program"
    echo "  bt       - Backtrace on crash"
    echo "  quit     - Exit gdb"
    echo ""
    
    gdb ./build/HardwareMonitor
}

# Run with valgrind memory check
run_with_valgrind() {
    if ! command -v valgrind >/dev/null 2>&1; then
        print_error "valgrind not installed"
        print_info "Install with: sudo apt-get install valgrind"
        exit 1
    fi
    
    print_info "Running with valgrind memory checker..."
    print_info "This will be slow but will detect memory leaks"
    echo ""
    
    valgrind --leak-check=full --show-leak-kinds=all \
             --track-origins=yes --verbose \
             ./build/HardwareMonitor
}

# Display usage
usage() {
    cat << EOF
Hardware Monitor - Run Script

Usage: $0 [OPTIONS]

OPTIONS:
    -h, --help          Show this help message
    -i, --info          Show system information before running
    -c, --check         Check for potential issues before running
    -l, --log           Run with logging to file
    -p, --perf          Run with performance monitoring (requires perf)
    -d, --debug         Run with gdb debugger
    -v, --valgrind      Run with valgrind memory checker
    
Examples:
    $0                  # Run normally
    $0 -i               # Show system info and run
    $0 -c -i            # Check issues, show info, then run
    $0 -l               # Run with logging
    $0 -d               # Run in debugger

EOF
}

# Parse arguments
SHOW_INFO=false
CHECK_ISSUES=false
USE_LOGGING=false
USE_PERF=false
USE_DEBUGGER=false
USE_VALGRIND=false

while [[ $# -gt 0 ]]; do
    case $1 in
        -h|--help)
            usage
            exit 0
            ;;
        -i|--info)
            SHOW_INFO=true
            shift
            ;;
        -c|--check)
            CHECK_ISSUES=true
            shift
            ;;
        -l|--log)
            USE_LOGGING=true
            shift
            ;;
        -p|--perf)
            USE_PERF=true
            shift
            ;;
        -d|--debug)
            USE_DEBUGGER=true
            shift
            ;;
        -v|--valgrind)
            USE_VALGRIND=true
            shift
            ;;
        *)
            print_error "Unknown option: $1"
            usage
            exit 1
            ;;
    esac
done

# Main execution
main() {
    echo ""
    print_info "Hardware Monitor - Run Script"
    echo ""
    
    # Check if build exists
    check_build
    
    # Show system info if requested
    if [ "$SHOW_INFO" = true ]; then
        show_system_info
    fi
    
    # Check for issues if requested
    if [ "$CHECK_ISSUES" = true ]; then
        check_issues
    fi
    
    print_info "Starting Hardware Monitor..."
    echo ""
    
    # Run based on options
    if [ "$USE_DEBUGGER" = true ]; then
        run_with_debugger
    elif [ "$USE_VALGRIND" = true ]; then
        run_with_valgrind
    elif [ "$USE_PERF" = true ]; then
        run_with_perf
    elif [ "$USE_LOGGING" = true ]; then
        run_with_logging
    else
        ./build/HardwareMonitor
    fi
}

main