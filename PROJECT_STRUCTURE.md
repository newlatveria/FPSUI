# Hardware Monitor - Project Structure

## Directory Layout

```
hardware-monitor/
│
├── Source Files (Main Code)
│   ├── main.cpp                    # Application entry point
│   ├── HardwareMonitor.h           # Hardware monitoring interface
│   ├── HardwareMonitor.cpp         # Hardware monitoring implementation
│   ├── Camera.h                    # Camera interface
│   ├── Camera.cpp                  # Camera implementation
│   ├── Browser.h                   # Web browser interface
│   ├── Browser.cpp                 # Secure web browser implementation
│   ├── Settings.h                  # Application settings structure
│   ├── Settings.cpp                # Settings management
│   ├── Renderer.h                  # OpenGL renderer interface
│   ├── Renderer.cpp                # Renderer implementation
│   ├── UI.h                        # ImGui UI interface
│   └── UI.cpp                      # UI rendering implementation
│
├── Build Configuration
│   └── CMakeLists.txt              # CMake build configuration
│
├── Scripts
│   ├── install.sh                  # Dependency installation script
│   ├── build.sh                    # Build automation script
│   └── run.sh                      # Run wrapper with options
│
├── Documentation
│   ├── README.md                   # Main documentation
│   ├── PROJECT_STRUCTURE.md        # This file
│   └── LICENSE                     # License file (if applicable)
│
├── Dependencies (git submodule or manual)
│   └── imgui/                      # ImGui library
│       ├── imgui.h
│       ├── imgui.cpp
│       ├── imgui_*.cpp
│       └── backends/
│           ├── imgui_impl_glfw.h
│           ├── imgui_impl_glfw.cpp
│           ├── imgui_impl_opengl3.h
│           └── imgui_impl_opengl3.cpp
│
└── build/                          # Build output (generated)
    ├── CMakeCache.txt
    ├── CMakeFiles/
    ├── Makefile
    └── HardwareMonitor             # Final executable
```

## File Purposes

### Core Application Files

| File | Lines | Purpose |
|------|-------|---------|
| `main.cpp` | ~250 | Application lifecycle, window creation, main loop |
| `HardwareMonitor.h/cpp` | ~450 | System metrics collection via Linux tools |
| `Camera.h/cpp` | ~130 | First-person camera with collision detection |
| `Browser.h/cpp` | ~180 | Secure web content fetching and parsing |
| `Settings.h/cpp` | ~40 | Application settings structure |
| `Renderer.h/cpp` | ~230 | OpenGL rendering, shaders, scene management |
| `UI.h/cpp` | ~420 | ImGui UI panels and world-space rendering |

**Total Source Lines**: ~1,700 (excluding ImGui)

### Build and Automation Files

| File | Purpose |
|------|---------|
| `CMakeLists.txt` | CMake configuration for cross-platform builds |
| `install.sh` | Automated dependency installation for multiple distros |
| `build.sh` | Build automation with multiple options |
| `run.sh` | Convenient wrapper for running with debug/log options |

### Documentation Files

| File | Purpose |
|------|---------|
| `README.md` | User-facing documentation, installation, usage |
| `PROJECT_STRUCTURE.md` | Developer documentation, architecture overview |
| `LICENSE` | Software license (MIT/GPL/etc.) |

## Component Dependencies

```
main.cpp
  ├── HardwareMonitor
  ├── Camera
  ├── Browser
  ├── Settings
  ├── Renderer
  └── UI
      ├── HardwareMonitor (read-only)
      ├── Camera (modify)
      ├── Browser (modify)
      └── Settings (modify)

Renderer
  └── (OpenGL, GLEW, GLM)

UI
  └── (ImGui, GLM)

HardwareMonitor
  └── (Linux system tools via popen)

Browser
  └── (curl via system call)
```

## Module Boundaries

### HardwareMonitor Module
- **Responsibility**: System metrics collection
- **Thread**: Separate monitoring thread
- **External Dependencies**: Linux CLI tools (top, sensors, nvidia-smi, etc.)
- **Output**: CPUData, MemoryData, GPUData, DiskData, NetworkData

### Camera Module
- **Responsibility**: User navigation
- **Thread**: Main thread
- **External Dependencies**: GLFW, GLM
- **Output**: View matrix for rendering

### Browser Module
- **Responsibility**: Web content fetching
- **Thread**: Async loading via std::thread
- **External Dependencies**: curl
- **Security**: URL sanitization, command injection prevention

### Renderer Module
- **Responsibility**: 3D scene rendering
- **Thread**: Main thread
- **External Dependencies**: OpenGL, GLEW, GLM
- **Output**: Rendered 3D environment

### UI Module
- **Responsibility**: User interface rendering
- **Thread**: Main thread
- **External Dependencies**: ImGui, GLM
- **Output**: Hardware panels, settings, browser UI

### Settings Module
- **Responsibility**: Configuration management
- **Thread**: Main thread
- **External Dependencies**: None
- **Output**: Application settings state

## Build Output

After running `./build.sh`, the following will be generated:

```
build/
├── CMakeCache.txt          # CMake configuration cache
├── CMakeFiles/             # CMake internal files
├── Makefile                # Generated makefile
├── HardwareMonitor         # Final executable (~2-3 MB)
└── *.o                     # Object files for each .cpp
```

## Runtime Requirements

### Required System Tools
- `top` - CPU usage monitoring
- `ps` - Process information
- `df` - Disk usage
- `ip` - Network interface info

### Optional System Tools
- `sensors` - Temperature monitoring (lm-sensors package)
- `nvidia-smi` - NVIDIA GPU monitoring
- `iostat` - Disk I/O statistics (sysstat package)
- `curl` - Web browser functionality

### Runtime Files Read
- `/proc/cpuinfo` - CPU information
- `/proc/meminfo` - Memory information
- `/sys/class/net/*/statistics/*` - Network statistics

## Memory Layout (Approximate)

```
Stack (per thread):
  - Main thread: ~8 MB
  - Monitor thread: ~8 MB

Heap:
  - HardwareMonitor history: ~100 KB
  - ImGui context: ~2 MB
  - OpenGL buffers: ~5 MB
  - String buffers: ~1 MB

Code + Data:
  - Executable: ~2-3 MB
  - Shared libraries: ~50-100 MB (OpenGL, GLFW, GLEW)

Total typical usage: ~80-120 MB
```

## Development Workflow

1. **Setup**: `./install.sh` (one time)
2. **Build**: `./build.sh`
3. **Test**: `./run.sh -i -c`
4. **Debug**: `./run.sh -d`
5. **Clean Build**: `./build.sh -c`
6. **Rebuild & Run**: `./build.sh -c -r`

## Adding New Features

### Adding a New Monitoring Metric

1. Add data structure to `HardwareMonitor.h`
2. Implement collection in `HardwareMonitor.cpp::update_XXX()`
3. Add to `monitor_loop()` execution
4. Add getter function
5. Add UI rendering in `UI.cpp::render_hardware_panel()`

### Adding a New UI Panel

1. Add panel state to appropriate state struct
2. Create rendering function in `UI.cpp`
3. Add world position in `UI::render_world_space_ui()`
4. Add toggle key in `main.cpp::key_callback()`
5. Update screen HUD in `UI::render_screen_hud()`

### Adding a New 3D Object

1. Add geometry data to `Renderer.cpp`
2. Create rendering function
3. Call from `Renderer::render_scene()`
4. Add collision detection in `Camera.cpp` if needed

## Testing Checklist

- [ ] CPU monitoring works
- [ ] Memory monitoring works
- [ ] Temperature monitoring works (if sensors available)
- [ ] GPU monitoring works (if NVIDIA GPU available)
- [ ] Disk monitoring works
- [ ] Network monitoring works
- [ ] Camera movement responds to WASD
- [ ] Camera rotation responds to mouse
- [ ] Collision detection prevents wall clipping
- [ ] Web browser loads pages
- [ ] Web browser sanitizes URLs properly
- [ ] Settings persist during session
- [ ] All UI panels are visible and readable
- [ ] FPS stays above 60 (on capable hardware)
- [ ] No memory leaks (test with valgrind)
- [ ] Clean shutdown without crashes

## Performance Benchmarks

Expected performance on modern hardware:
- **FPS**: 60+ (VSync on), 200+ (VSync off)
- **CPU Usage**: 5-10% (one core)
- **Memory Usage**: 80-120 MB
- **Monitoring Overhead**: < 1% CPU per monitoring thread cycle

## Known Limitations

1. **Platform**: Linux only (uses /proc, system commands)
2. **GPU**: Only NVIDIA GPUs supported (via nvidia-smi)
3. **Browser**: Text-only, no JavaScript/CSS rendering
4. **Settings**: No persistence between sessions (yet)
5. **Monitoring**: Depends on external CLI tools being installed