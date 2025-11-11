#!/bin/bash

# Hardware Monitor - Installation Script
# Installs dependencies and sets up the project

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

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

# Detect Linux distribution
detect_distro() {
    if [ -f /etc/os-release ]; then
        . /etc/os-release
        echo "$ID"
    else
        print_error "Cannot detect Linux distribution"
        exit 1
    fi
}

# Install dependencies for Ubuntu/Debian
install_ubuntu_debian() {
    print_info "Installing dependencies for Ubuntu/Debian..."
    
    sudo apt-get update
    
    # Build tools
    sudo apt-get install -y \
        build-essential \
        cmake \
        pkg-config \
        git
    
    # Graphics libraries
    sudo apt-get install -y \
        libglfw3-dev \
        libglew-dev \
        libglm-dev
    
    # Monitoring tools
    sudo apt-get install -y \
        lm-sensors \
        sysstat \
        curl
    
    print_success "Dependencies installed successfully"
}

# Install dependencies for Arch Linux
install_arch() {
    print_info "Installing dependencies for Arch Linux..."
    
    sudo pacman -Sy --needed --noconfirm \
        base-devel \
        cmake \
        glfw-x11 \
        glew \
        glm \
        lm-sensors \
        sysstat \
        curl \
        git
    
    print_success "Dependencies installed successfully"
}

# Install dependencies for Fedora
install_fedora() {
    print_info "Installing dependencies for Fedora..."
    
    sudo dnf install -y \
        gcc-c++ \
        cmake \
        pkgconfig \
        git \
        glfw-devel \
        glew-devel \
        glm-devel \
        lm_sensors \
        sysstat \
        curl
    
    print_success "Dependencies installed successfully"
}

# Install dependencies for openSUSE
install_opensuse() {
    print_info "Installing dependencies for openSUSE..."
    
    sudo zypper install -y \
        gcc-c++ \
        cmake \
        pkg-config \
        git \
        glfw-devel \
        glew-devel \
        glm-devel \
        sensors \
        sysstat \
        curl
    
    print_success "Dependencies installed successfully"
}

# Configure sensors
configure_sensors() {
    print_info "Configuring lm-sensors..."
    
    if command -v sensors-detect >/dev/null 2>&1; then
        print_warning "Running sensors-detect requires root privileges"
        print_info "This will detect hardware monitoring chips"
        echo ""
        
        read -p "Do you want to run sensors-detect? (y/n): " -n 1 -r
        echo ""
        
        if [[ $REPLY =~ ^[Yy]$ ]]; then
            sudo sensors-detect --auto
            print_success "Sensors configured"
            
            # Test sensors
            if sensors >/dev/null 2>&1; then
                print_success "Sensors are working correctly"
                echo ""
                sensors
            else
                print_warning "Sensors may not be working properly"
            fi
        else
            print_info "Skipping sensor configuration"
        fi
    fi
}

# Check for NVIDIA GPU
check_nvidia() {
    print_info "Checking for NVIDIA GPU..."
    
    if lspci | grep -i nvidia >/dev/null 2>&1; then
        print_success "NVIDIA GPU detected"
        
        if ! command -v nvidia-smi >/dev/null 2>&1; then
            print_warning "nvidia-smi not found. GPU monitoring will not work."
            print_info "Please install NVIDIA drivers for GPU monitoring support"
        else
            print_success "nvidia-smi is available"
            nvidia-smi --query-gpu=name --format=csv,noheader
        fi
    else
        print_info "No NVIDIA GPU detected"
        print_info "GPU monitoring will be disabled"
    fi
}

# Display usage
usage() {
    cat << EOF
Hardware Monitor - Installation Script

Usage: $0 [OPTIONS]

OPTIONS:
    -h, --help          Show this help message
    -y, --yes           Auto-confirm all prompts
    --no-sensors        Skip sensor configuration
    --deps-only         Only install dependencies, don't configure

Supported Distributions:
    - Ubuntu/Debian
    - Arch Linux
    - Fedora
    - openSUSE

EOF
}

# Parse command line arguments
AUTO_YES=false
SKIP_SENSORS=false
DEPS_ONLY=false

while [[ $# -gt 0 ]]; do
    case $1 in
        -h|--help)
            usage
            exit 0
            ;;
        -y|--yes)
            AUTO_YES=true
            shift
            ;;
        --no-sensors)
            SKIP_SENSORS=true
            shift
            ;;
        --deps-only)
            DEPS_ONLY=true
            shift
            ;;
        *)
            print_error "Unknown option: $1"
            usage
            exit 1
            ;;
    esac
done

# Main installation
main() {
    echo ""
    print_info "=========================================="
    print_info "Hardware Monitor - Installation Script"
    print_info "=========================================="
    echo ""
    
    # Detect distribution
    DISTRO=$(detect_distro)
    print_info "Detected distribution: $DISTRO"
    echo ""
    
    # Confirm installation
    if [ "$AUTO_YES" = false ]; then
        read -p "Do you want to install dependencies? (y/n): " -n 1 -r
        echo ""
        if [[ ! $REPLY =~ ^[Yy]$ ]]; then
            print_info "Installation cancelled"
            exit 0
        fi
    fi
    
    # Install based on distribution
    case $DISTRO in
        ubuntu|debian|linuxmint|pop)
            install_ubuntu_debian
            ;;
        arch|manjaro|endeavouros)
            install_arch
            ;;
        fedora|rhel|centos)
            install_fedora
            ;;
        opensuse*|sles)
            install_opensuse
            ;;
        *)
            print_error "Unsupported distribution: $DISTRO"
            print_info "Please install dependencies manually:"
            echo "  - build-essential (gcc, g++, make)"
            echo "  - cmake"
            echo "  - libglfw3-dev"
            echo "  - libglew-dev"
            echo "  - libglm-dev"
            echo "  - lm-sensors"
            echo "  - sysstat"
            echo "  - curl"
            exit 1
            ;;
    esac
    
    if [ "$DEPS_ONLY" = true ]; then
        print_success "Dependencies installed"
        exit 0
    fi
    
    echo ""
    
    # Configure sensors
    if [ "$SKIP_SENSORS" = false ]; then
        configure_sensors
    fi
    
    echo ""
    
    # Check for NVIDIA GPU
    check_nvidia
    
    echo ""
    print_success "=========================================="
    print_success "Installation completed successfully!"
    print_success "=========================================="
    echo ""
    print_info "Next steps:"
    echo "  1. Run: ./build.sh         # Build the project"
    echo "  2. Run: ./build.sh -r      # Build and run"
    echo ""
    print_info "Or build manually:"
    echo "  mkdir build && cd build"
    echo "  cmake .."
    echo "  make -j\$(nproc)"
    echo "  ./HardwareMonitor"
    echo ""
}

# Check if running as root
if [ "$EUID" -eq 0 ]; then
    print_warning "Running as root is not recommended"
    print_info "This script will use sudo when needed"
    sleep 2
fi

# Run main function
main