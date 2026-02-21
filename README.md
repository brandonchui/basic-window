# basic-window

Minimal Win32 Window for getting started with Direct 3D.

## Requirements

- Windows 10/11
- CMake 3.24+
- Ninja
- MSVC Compiler (comes with Visual Studio)

## Build

```powershell
.\build.ps1 -build       # build only
.\build.ps1 -run         # build and run
.\build.ps1 -clean       # delete build directory
```

## Non Visual Studio Editors
The Ninja build generates `compile_commands.json` in `build/`. Any editor with `clangd` or CMake support will pick it up automatically.

## Visual Studio
Generate a solution in the project root:

```powershell
.\build.ps1 -vs
```

Open `BasicWindow.sln` in Visual Studio. Right-click **BasicWindow** in Solution Explorer and select **Set as Startup Project**, then build and run as usual.

## Shaders
Files in the `shaders/` directory are automatically copied next to the executable on every build (CMake postbuild).

## License
MIT
