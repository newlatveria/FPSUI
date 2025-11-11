# Hardware Monitor - Setup Checklist

Complete setup guide with verification steps.

## 📋 Pre-Setup Checklist

- [ ] Running Linux (Ubuntu/Debian/Arch/Fedora/openSUSE)
- [ ] Have sudo/root access
- [ ] Internet connection available
- [ ] At least 500 MB free disk space
- [ ] OpenGL 3.3+ capable graphics card

## 🎯 Quick Setup (One Command)

```bash
chmod +x install.sh build.sh run.sh && ./install.sh -y && ./build.sh -r
```

If this works, you're done! If not, follow the detailed steps below.

---

## 📦 Step 1: Install Dependencies

### Option A: Using install.sh (Recommended)

```bash
# Make executable
chmod +x install.sh

# Run installer
./install.sh

# Or auto-confirm
./install.sh -y
```

**Verify:**
```bash
cmake --version          # Should show version 3.10+
g++ --version            # Should show GCC version
pkg-config --version     # Should show version
```

- [ ] CMake installed
- [ ] C++ compiler installed
- [ ] pkg-config installed

### Option B: Manual Installation

#### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake pkg-config git
sudo apt-get install -y libglfw3-dev libglew-dev libglm-dev
sudo apt-get install -y lm-sensors sysstat curl
```

#### Arch Linux
```bash
sudo pacman -Sy --needed base-devel cmake glfw-x11 glew glm
sudo pacman -S --needed lm-sensors sysstat curl git
```

#### Fedora
```bash
sudo dnf install -y gcc-c++ cmake pkgconfig git
sudo dnf install -y glfw-devel glew-devel glm-devel
sudo dnf install -y lm_sensors sysstat curl
```

**Verify each package:**
- [ ] build-essential / base-devel
- [ ] cmake
- [ ] libglfw3-dev / glfw-devel
- [ ] libglew-dev / glew-devel
- [ ] libglm-dev / glm-devel
- [ ] lm-sensors
- [ ] sysstat (iostat)
- [ ] curl
- [ ] git

---

## 📂 Step 2: Project Setup

### Get the Source Code

**Option A: Git Clone**
```bash
git clone <repository-url> hardware-monitor
cd hardware-monitor
```

**Option B: Download and Extract**
```bash
# Download zip/tarball
# Extract to hardware-monitor/
cd hardware-monitor
```

**Verify:**
```bash
ls -la
```

You should see:
- [ ] main.cpp
- [ ] HardwareMonitor.h/cpp
- [ ] Camera.h/cpp
- [ ] Browser.h/cpp
- [ ] Settings.h/cpp
- [ ] Renderer.h/cpp
- [ ] UI.h/cpp
- [ ] CMakeLists.txt
- [ ] install.sh
- [ ] build.sh
- [ ] run.sh
- [ ] Makefile
- [ ] README.md

---

## 🎨 Step 3: Get ImGui

### Option A: Using build.sh (Automatic)
```bash
./build.sh  # Downloads ImGui automatically
```

### Option B: Using Makefile
```bash
make imgui
```

### Option C: Manual Download
```bash
git clone --depth 1 https://github.com/ocornut/imgui.git
```

**Verify:**
```bash
ls imgui/
```

You should see:
- [ ] imgui.h
- [ ] imgui.cpp
- [ ] imgui_draw.cpp
- [ ] imgui_tables.cpp
- [ ] imgui_widgets.cpp
- [ ] backends/imgui_impl_glfw.cpp
- [ ] backends/imgui_impl_opengl3.cpp

---

## 🔧 Step 4: Configure Hardware Monitoring

### Setup Sensors (for Temperature Monitoring)

```bash
sudo sensors-detect
```

Answer "yes" to all questions, then:

```bash
sensors
```

**Verify:**
- [ ] Temperature readings show up
- [ ] No errors displayed

If sensors not working:
- [ ] Check if lm-sensors is installed
- [ ] Run sensors-detect again
- [ ] Reboot if necessary

### Check GPU Monitoring (NVIDIA Only)

```bash
nvidia-smi
```

**If successful:**
- [ ] GPU name displayed
- [ ] Memory info shown
- [ ] Temperature reading present

**If failed:**
- [ ] Install NVIDIA drivers
- [ ] Or continue without GPU monitoring

### Test Other Monitoring Tools

```bash
# CPU monitoring
top -bn1 | grep "Cpu(s)"

# Disk usage
df -h /

# Network interface
ip route | grep default

# Disk I/O
iostat -d
```

- [ ] CPU usage shows
- [ ] Disk usage shows
- [ ] Network interface detected
- [ ] iostat works

---

## 🏗️ Step 5: Build the Project

### Option A: Using build.sh

```bash
# Make executable
chmod +x build.sh

# Build
./build.sh

# Or build and run
./build.sh -r

# Or clean build
./build.sh -c
```

### Option B: Using Makefile

```bash
# Build
make

# Or build and run
make run

# Or clean build
make clean && make
```

### Option C: Manual CMake

```bash
mkdir build
cd build
cmake ..
make -j$(nproc)
cd ..
```

**Verify Build:**
```bash
ls -lh build/HardwareMonitor
```

- [ ] Executable exists
- [ ] Size is 2-3 MB
- [ ] Has execute permissions

**Test Build:**
```bash
./build/HardwareMonitor --version 2>&1 || echo "Build successful"
```

---

## 🚀 Step 6: Run the Application

### Option A: Using run.sh

```bash
# Make executable
chmod +x run.sh

# Run normally
./run.sh

# Or with system info
./run.sh -i

# Or with checks
./run.sh -c -i
```

### Option B: Direct Execution

```bash
./build/HardwareMonitor
```

### Option C: Using Makefile

```bash
make run
```

---

## ✅ Step 7: Verify Everything Works

### In the Application:

**Basic Controls:**
- [ ] WASD keys move camera
- [ ] Mouse controls view direction
- [ ] ESC toggles mouse capture

**UI Elements:**
- [ ] North wall shows hardware stats
- [ ] FPS counter updates
- [ ] CPU usage shows
- [ ] Memory usage shows
- [ ] F1 opens help window
- [ ] F2 opens settings panel
- [ ] F3 opens browser panel
- [ ] H toggles hardware monitor

**Hardware Monitoring:**
- [ ] FPS displays correctly
- [ ] CPU percentage shows
- [ ] CPU temperature shows (if sensors work)
- [ ] Memory usage shows
- [ ] GPU stats show (if NVIDIA GPU present)
- [ ] Disk usage shows
- [ ] Network traffic shows

**Settings Panel (F2):**
- [ ] Can toggle stats visibility
- [ ] UI scale slider works
- [ ] Update interval slider works
- [ ] Camera speed slider works
- [ ] Mouse sensitivity slider works

**Browser Panel (F3):**
- [ ] Can enter URL
- [ ] Quick links work
- [ ] Loading indicator shows
- [ ] Content displays

**Performance:**
- [ ] FPS is 60+ (or matches VSync)
- [ ] No lag when moving
- [ ] UI is responsive
- [ ] No stuttering

---

## 🐛 Troubleshooting Checklist

### Build Issues

**"CMake not found"**
- [ ] Install CMake: `sudo apt-get install cmake`
- [ ] Verify: `cmake --version`

**"GLFW not found"**
- [ ] Install GLFW: `sudo apt-get install libglfw3-dev`
- [ ] Verify: `pkg-config --modversion glfw3`

**"GLEW not found"**
- [ ] Install GLEW: `sudo apt-get install libglew-dev`
- [ ] Verify: `pkg-config --modversion glew`

**"ImGui not found"**
- [ ] Check imgui/ directory exists
- [ ] Run: `git clone https://github.com/ocornut/imgui.git`
- [ ] Verify: `ls imgui/imgui.h`

### Runtime Issues

**"No temperature data"**
- [ ] Run: `sudo sensors-detect`
- [ ] Answer yes to all questions
- [ ] Test: `sensors`
- [ ] Reboot if needed

**"GPU shows N/A"**
- [ ] Check: `lspci | grep -i nvidia`
- [ ] Install NVIDIA drivers if present
- [ ] Test: `nvidia-smi`
- [ ] Note: Only NVIDIA GPUs supported

**"Browser doesn't work"**
- [ ] Check: `which curl`
- [ ] Install: `sudo apt-get install curl`
- [ ] Test: `curl -s https://example.com`

**"Low FPS / Laggy"**
- [ ] Check GPU drivers: `glxinfo | grep "OpenGL renderer"`
- [ ] Update drivers if needed
- [ ] Increase update interval in settings
- [ ] Disable graphs in settings

**"Crash on startup"**
- [ ] Check log: `./run.sh -l`
- [ ] Run in debug: `./run.sh -d`
- [ ] Check GL version: `glxinfo | grep "OpenGL version"`
- [ ] Must be 3.3 or higher

---

## 📊 Performance Verification

Run these checks to ensure optimal performance:

```bash
# System resources
./run.sh -i

# Check for issues
./run.sh -c

# Run with logging
./run.sh -l

# Monitor with top
top -p $(pgrep HardwareMonitor)
```

**Expected values:**
- [ ] FPS: 60+ (VSync on) or 200+ (VSync off)
- [ ] CPU: 5-15% total usage
- [ ] RAM: 80-150 MB
- [ ] GPU: < 20% usage

---

## 🎉 Success Criteria

You've successfully set up Hardware Monitor if:

- [x] Application builds without errors
- [x] Application starts without crashes
- [x] You can move around the 3D room
- [x] Hardware stats display on walls
- [x] All keyboard shortcuts work
- [x] FPS is smooth (60+)
- [x] Settings can be adjusted
- [x] Browser can load pages

---

## 📝 Post-Setup Tasks

### Optional Enhancements

**Create Desktop Shortcut:**
```bash
cat > ~/.local/share/applications/hardware-monitor.desktop << EOF
[Desktop Entry]
Type=Application
Name=Hardware Monitor
Exec=/path/to/hardware-monitor/build/HardwareMonitor
Icon=utilities-system-monitor
Terminal=false
Categories=System;Monitor;
EOF
```

**Create Alias:**
```bash
echo "alias hwmon='cd /path/to/hardware-monitor && ./run.sh'" >> ~/.bashrc
source ~/.bashrc
```

**Setup Logging:**
```bash
mkdir -p ~/logs
echo "./run.sh -l > ~/logs/hwmon_\$(date +%Y%m%d).log" > run_logged.sh
chmod +x run_logged.sh
```

---

## 📚 Next Steps

Now that everything is working:

1. [ ] Read QUICKSTART.md for controls and tips
2. [ ] Read README.md for detailed documentation
3. [ ] Explore all UI panels (F1, F2, F3, H)
4. [ ] Adjust settings to your preference
5. [ ] Try the web browser feature
6. [ ] Monitor your system under load
7. [ ] Check PROJECT_STRUCTURE.md if modifying code

---

## 🆘 Still Having Issues?

1. **Check logs:**
   ```bash
   ./run.sh -l
   ```

2. **Verify dependencies:**
   ```bash
   ./build.sh -d
   ```

3. **Try clean build:**
   ```bash
   ./build.sh -c -r
   ```

4. **Check system compatibility:**
   ```bash
   ./run.sh -i
   ```

5. **Run diagnostics:**
   ```bash
   glxinfo | grep "OpenGL"
   sensors
   nvidia-smi
   ```

If all else fails, open an issue with:
- Your Linux distribution and version
- Output of `./run.sh -i`
- Build log from `./build.sh`
- Error messages

---

## ✨ Congratulations!

You've successfully set up Hardware Monitor! Enjoy monitoring your system in 3D!
