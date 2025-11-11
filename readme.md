# FPS Hardware Monitor - Refactored

A 3D hardware monitoring application with world-space UI panels for Linux systems.

## Features

- **Real-time Hardware Monitoring**: CPU, Memory, GPU (NVIDIA), Disk, and Network stats
- **3D Environment**: Navigate a virtual room with collision detection
- **World-Space UI**: Monitor panels displayed on virtual walls
- **Web Browser**: Basic text-based browser with secure URL handling
- **Customizable Settings**: Adjust monitoring intervals, UI scale, camera controls
- **Historical Graphs**: Track performance over time

## Architecture

The project has been refactored into modular components:

```
├── main.cpp              # Application entry point and main loop
├── HardwareMonitor.h/cpp # Hardware data collection (threaded)
├── Camera.h/cpp          # First-person camera with collision detection
├── Browser.h/cpp         # Secure web browser with URL sanitization
├── Settings.h/cpp        # Application settings management
├── Renderer.h/cpp        # OpenGL rendering (room, cubes, shaders)
├── UI.h/cpp              # ImGui UI rendering (panels, HUD)
└── CMakeLists.txt        # Build configuration
```

## Security Improvements

### Browser Security
- **URL Sanitization**: All URLs are validated before execution
- **Command Injection Prevention**: Dangerous shell metacharacters are blocked
- **Regex Validation**: Only properly formatted HTTP/HTTPS URLs are accepted
- **Temp File Usage**: Safer curl execution via temporary files
- **Size Limits**: 5MB max file size, 10 second timeout

## Dependencies

### Required
- **CMake** >= 3.10
- **C++17** compiler (GCC/Clang)
- **OpenGL** 3.3+
- **GLFW3**
- **GLEW**
- **GLM** (OpenGL Mathematics)
- **ImGui** (included as source)

### Linux Tools (for monitoring)
- `top` - CPU usage
- `sensors` (lm-sensors) - Temperature readings
- `nvidia-smi` - GPU stats (optional, for NVIDIA GPUs)
- `iostat` (sysstat) - Disk I/O
- `curl` - Web browser functionality

## Installation

### Quick Start (Automated)
```bash
# Clone repository
git clone <repository-url>
cd hardware-monitor

# Make scripts executable
chmod +x install.sh build.sh

# Install dependencies
./install.sh

# Build and run
./build.sh -r
```

### Manual Installation

#### Ubuntu/Debian
```bash
# Install dependencies
sudo apt-get update
sudo apt-get install build-essential cmake
sudo apt-get install libglfw3-dev libglew-dev libglm-dev
sudo apt-get install lm-sensors sysstat curl

# Clone repository
git clone <repository-url>
cd hardware-monitor

# Download ImGui (if not included)
git clone https://github.com/ocornut/imgui.git

# Build
mkdir build && cd build
cmake ..
make -j$(nproc)

# Run
./HardwareMonitor
```

#### Arch Linux
```bash
# Install dependencies
sudo pacman -S base-devel cmake glfw-x11 glew glm lm-sensors sysstat curl

# Build and run (same as above)
```

#### Fedora
```bash
# Install dependencies
sudo dnf install gcc-c++ cmake pkgconfig git
sudo dnf install glfw-devel glew-devel glm-devel
sudo dnf install lm_sensors sysstat curl

# Build and run (same as above)
```

## Build Scripts

### install.sh
Automated dependency installation with distribution detection:
```bash
./install.sh              # Interactive installation
./install.sh -y           # Auto-confirm all prompts
./install.sh --no-sensors # Skip sensor configuration
./install.sh --deps-only  # Only install dependencies
```

Supports: Ubuntu, Debian, Arch, Manjaro, Fedora, openSUSE

### build.sh
Automated build with multiple options:
```bash
./build.sh              # Normal build
./build.sh -r           # Build and run
./build.sh -c           # Clean build
./build.sh -c -r        # Clean build and run
./build.sh -d           # Check dependencies only
./build.sh --skip-imgui # Skip ImGui download
```

## Usage

### Controls
- **WASD** - Move around the virtual room
- **Mouse** - Look around (FPS-style)
- **ESC** - Toggle mouse capture (required to click UI buttons)
- **H** - Toggle main hardware monitor HUD
- **F1** - Toggle help window
- **F2** - Toggle settings panel
- **F3** - Toggle web browser
- **F11** - Toggle fullscreen

### UI Panels

#### North Wall - Hardware Monitor
Displays real-time system metrics:
- FPS and performance graphs
- CPU usage, temperature, frequency
- Memory usage
- GPU stats (if NVIDIA GPU detected)
- Disk usage and I/O
- Network traffic

#### East Wall - Settings
Configure application behavior:
- Toggle visible statistics
- Adjust UI scale
- Set monitoring update interval
- Configure camera speed/sensitivity
- Mouse axis inversion options

#### West Wall - Browser
Simple text-based web browser:
- Enter URLs manually
- Quick links (Google, GitHub, Reddit, HN)
- HTML content extraction
- Secure URL validation

## Configuration

Settings are currently stored in memory. To persist settings between sessions, consider implementing a configuration file (JSON/TOML).

## Known Limitations

- **Linux Only**: Uses Linux-specific system tools and `/proc` filesystem
- **NVIDIA GPUs Only**: GPU monitoring requires `nvidia-smi`
- **Text Browser**: Only displays extracted text from HTML (no rendering)
- **No Settings Persistence**: Settings reset on restart

## Performance Tips

1. **Increase Update Interval**: Set to 2-5 seconds in Settings for lower CPU usage
2. **Disable Graphs**: Turn off graph rendering if not needed
3. **Reduce History Size**: Lower the number of samples stored for graphs

## Troubleshooting

### No Temperature Data
```bash
# Detect sensors
sudo sensors-detect
# Follow prompts, then:
sensors
```

### No GPU Stats
Ensure NVIDIA drivers and `nvidia-smi` are installed:
```bash
nvidia-smi
```

### High CPU Usage
- Increase the monitoring update interval (Settings panel)
- The monitoring thread uses system calls which can be expensive

## Future Improvements

- [ ] Configuration file support (JSON/TOML)
- [ ] AMD/Intel GPU support
- [ ] Process manager with kill capability
- [ ] Network interface selection
- [ ] Temperature alerts/warnings
- [ ] Export monitoring data to CSV
- [ ] Multiple room layouts
- [ ] Plugin system for custom metrics

## License

[Specify your license here]

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues.

## Credits

- **ImGui**: Omar Cornut and contributors
- **GLFW**: Marcus Geelnard, Camilla Löwy, and contributors
- **GLM**: G-Truc Creation

## Security Notice

While the browser component has been hardened against common injection attacks, it should **not** be used for sensitive browsing. It's designed for simple text-based content viewing only.
