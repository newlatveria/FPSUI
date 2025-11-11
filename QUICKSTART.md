# Hardware Monitor - Quick Start Guide

## 🚀 One-Command Setup

```bash
# Make scripts executable and run installation
chmod +x install.sh build.sh run.sh && ./install.sh -y && ./build.sh -r
```

## 📋 Step-by-Step Setup

### 1. Make Scripts Executable
```bash
chmod +x install.sh build.sh run.sh
```

### 2. Install Dependencies
```bash
./install.sh
```
This will automatically:
- Detect your Linux distribution
- Install all required packages
- Configure hardware sensors
- Check for NVIDIA GPU

### 3. Build the Project
```bash
./build.sh
```
This will:
- Download ImGui if needed
- Run CMake configuration
- Compile the source code
- Create the executable in `build/HardwareMonitor`

### 4. Run the Application
```bash
./run.sh
```
Or directly:
```bash
./build/HardwareMonitor
```

## 🎮 Controls

### Movement
- **W/A/S/D** - Move forward/left/backward/right
- **Mouse** - Look around
- **ESC** - Toggle mouse capture (required to click UI!)

### Interface
- **H** - Toggle hardware monitor (North wall)
- **F1** - Toggle help window
- **F2** - Toggle settings (East wall)
- **F3** - Toggle web browser (West wall)
- **F11** - Toggle fullscreen

## 🗺️ Room Layout

```
        [North Wall - Hardware Monitor]
                     |
                     |
[West Wall]    [Pedestal]    [East Wall]
  Browser       (Center)      Settings
                     |
                     |
              [South Wall]
```

## 💡 Tips

### First Run
1. Press **ESC** to release the mouse cursor
2. Click **F1: Show Help** button to open help
3. Look at the **North wall** for hardware stats
4. Press **ESC** again to capture mouse and explore

### Navigation
- You spawn facing the North wall (hardware monitor)
- Turn 90° right to see the East wall (settings)
- Turn 90° left to see the West wall (browser)
- Collision detection prevents you from walking through walls

### Performance
- If FPS is low, press **F2** to open settings
- Increase "Update Interval" to 2-5 seconds
- Disable "Show Graphs in HUD" if not needed

### Web Browser
- Press **F3** to toggle the browser panel
- Look at the West wall (turn left from spawn)
- Enter a URL or use Quick Links
- Content is text-only (HTML stripped)

## 🔧 Troubleshooting

### "Application not built yet"
```bash
./build.sh
```

### "Missing dependencies"
```bash
./install.sh
```

### No temperature readings
```bash
sudo sensors-detect
# Answer 'yes' to all questions
sensors
```

### GPU stats show "N/A"
- Only NVIDIA GPUs are supported
- Check if drivers are installed:
```bash
nvidia-smi
```

### Browser doesn't work
```bash
# Install curl if missing
sudo apt-get install curl  # Ubuntu/Debian
sudo pacman -S curl        # Arch
```

### Low FPS
- Update graphics drivers
- Check GPU is being used:
```bash
glxinfo | grep "OpenGL renderer"
```

### Build fails
```bash
# Clean and rebuild
./build.sh -c
```

## 📊 What You'll See

### Hardware Monitor (North Wall)
- Real-time FPS counter with graph
- CPU usage, temperature, frequency
- Memory usage with percentage
- GPU stats (if available)
- Disk usage and I/O
- Network upload/download speeds

### Settings Panel (East Wall)
- Toggle which stats to show
- Adjust UI scale
- Change monitoring interval
- Configure camera controls
- Invert mouse axes

### Web Browser (West Wall)
- Text-based web browser
- Quick links to popular sites
- URL sanitization for security
- Loading indicator

## 🐛 Debug Options

### Run with logging
```bash
./run.sh -l
# Creates timestamped log file
```

### Run with system info
```bash
./run.sh -i
# Shows CPU, RAM, GPU before starting
```

### Check for issues
```bash
./run.sh -c
# Verifies all dependencies
```

### Run in debugger
```bash
./run.sh -d
# Starts in GDB for debugging
```

### Check memory leaks
```bash
./run.sh -v
# Runs with valgrind (slow)
```

## 📈 Expected Performance

### Modern Hardware (2020+)
- **FPS**: 200-300+ (VSync off)
- **CPU Usage**: 5-10%
- **RAM Usage**: 80-120 MB
- **GPU Usage**: < 10%

### Older Hardware (2015-2020)
- **FPS**: 60-120
- **CPU Usage**: 10-20%
- **RAM Usage**: 100-150 MB

## 🎯 Common Tasks

### Clean Build
```bash
./build.sh -c -r
```

### Update ImGui
```bash
cd imgui
git pull
cd ..
./build.sh -c
```

### Check Dependencies
```bash
./build.sh -d
```

### Run with All Checks
```bash
./run.sh -i -c
```

## 📝 Configuration

Settings are currently stored in memory. Planned features:
- Settings persistence to `~/.config/hardware-monitor/config.json`
- Custom monitoring intervals per metric
- Color scheme customization
- Key binding configuration

## 🔐 Security Notes

### Browser Security
- URLs are validated before use
- Shell injection prevention active
- Only HTTP/HTTPS allowed
- Content is sandboxed (no script execution)

### System Access
- Read-only access to `/proc`, `/sys`
- Only executes whitelisted commands
- No root privileges required (except sensors-detect)

## 📚 Next Steps

1. **Explore the room**: Walk around and check all panels
2. **Adjust settings**: Tune monitoring intervals and UI
3. **Try the browser**: Visit some websites (text-only)
4. **Monitor your system**: Run intensive tasks and watch metrics
5. **Customize**: Edit settings to your preference

## 🆘 Getting Help

### Check Logs
```bash
./run.sh -l
# Check the generated log file for errors
```

### System Information
```bash
./run.sh -i
# See what hardware is detected
```

### Verify Installation
```bash
./build.sh -d
# Check all dependencies
```

### Manual Testing
```bash
# Test monitoring tools manually
sensors          # Temperature
nvidia-smi       # GPU
top -bn1         # CPU
iostat           # Disk I/O
```

## ⚡ Performance Tuning

### For Best Performance
1. Close other applications
2. Set "Update Interval" to 1.0s (default)
3. Enable VSync for stable 60 FPS
4. Keep "Graph History Size" at 60 (default)

### For Lower Resource Usage
1. Set "Update Interval" to 3-5 seconds
2. Disable "Show Graphs in HUD"
3. Reduce "Graph History Size" to 30
4. Close unused UI panels (H, F2, F3)

## 🎉 You're Ready!

The application should now be running. Enjoy monitoring your system in 3D!

For detailed documentation, see `README.md`  
For architecture details, see `PROJECT_STRUCTURE.md`