# SFML Windows Starter — Beginner branch

A small, repeatable Windows starter for **SFML 3.x + C++17 or newer + MinGW-w64 + CMake**. It is deliberately opinionated: one compiler family, one build generator, one SFML major version, and a short setup path.

> Current default: SFML **3.1.0**, C++17, MinGW Makefiles, Debug, static SFML libraries, Graphics module only.

## What this repository does

- Downloads the selected SFML 3.x source tag with CMake `FetchContent`.
- Builds SFML with the same compiler used for your application, avoiding prebuilt-library/compiler mismatches.
- Keeps generated files and downloaded source in `build/` (ignored by Git).
- Provides a small interactive window demo to verify window creation, graphics, input, events and timing.
- Lets you override the SFML tag, C++ standard, Debug/Release and static/shared linkage without editing the source files.

It does **not** bundle MinGW, CMake, Git, SFML source or compiled libraries. Those are downloaded/installed on the computer where you build.

## Prerequisites

1. Windows 10/11, 64-bit.
2. MinGW-w64 GCC 9 or newer, with `g++` and `mingw32-make` available in `PATH`.
3. CMake 3.28 or newer: <https://cmake.org/download/>.
4. Git for Windows: <https://git-scm.com/download/win/>.
5. Internet access for the first build (CMake clones SFML from GitHub).
6. VS Code is optional. Recommended extensions: **C/C++** and **CMake Tools**.

Open a *new* PowerShell window after changing PATH. Check the tools:

```powershell
g++ --version
where.exe g++
mingw32-make --version
cmake --version
git --version
```

For this branch, `g++` and `mingw32-make` should belong to the same MinGW installation. Avoid mixing MSYS2 environments (for example, UCRT64 compiler with a different environment's make).

## First-time setup

1. Download this branch from GitHub, or clone it:

   ```powershell
   git clone -b beginner https://github.com/YOUR-USERNAME/YOUR-REPOSITORY.git
   cd YOUR-REPOSITORY
   ```

2. Open the folder in VS Code:

   ```powershell
   code .
   ```

3. Check prerequisites:

   ```powershell
   .\scripts\check-environment.ps1
   ```

4. Configure and build (first build downloads and compiles SFML):

   ```powershell
   .\scripts\build.ps1
   ```

5. Run the demo:

   ```powershell
   .\scripts\run.ps1
   ```

The executable is placed under `build/mingw-debug/bin/` for Debug, or `build/mingw-release/bin/` for Release.

## Choose your preferences

The build script exposes the common choices while keeping the default command short.

### Select an SFML 3.x release tag

```powershell
.\scripts\build.ps1 -SfmlVersion 3.1.0
```

`3.1.0` is the current stable release at the time this repository was prepared. You can enter another compatible **3.x** Git tag. This branch intentionally rejects SFML 2.x because its C++ API is different.

### Select the C++ language standard

```powershell
.\scripts\build.ps1 -CppStandard 20
```

Accepted values: `17`, `20`, `23`. SFML 3 requires C++17 or newer. Choose a standard supported by your installed compiler.

### Select Debug or Release

```powershell
.\scripts\build.ps1 -Configuration Release
```

### Choose shared or static SFML libraries

Static is the default and avoids having to place SFML DLLs beside the executable. To build shared libraries:

```powershell
.\scripts\build.ps1 -SharedLibraries ON
```

The script copies runtime DLL dependencies next to the executable when CMake can identify them. Static SFML removes the need to ship SFML DLLs, but a MinGW build may still depend on GCC runtime DLLs from your compiler distribution. Static builds are generally simpler to move between machines, but the executable can be larger.

### Combine options

```powershell
.\scripts\build.ps1 -SfmlVersion 3.1.0 -CppStandard 20 -Configuration Release -SharedLibraries OFF
```

If you change compiler installations, delete the `build/` directory before configuring again. CMake stores the compiler path in its cache.

## Build manually (without scripts)

```powershell
cmake --preset mingw-debug
cmake --build --preset mingw-debug --parallel
.\build\mingw-debug\bin\SFMLStarter.exe
```

For Release, replace `mingw-debug` with `mingw-release` in the first two commands and run `build\mingw-release\bin\SFMLStarter.exe`.

To override options manually:

```powershell
cmake --preset mingw-debug -DSFML_GIT_TAG=3.1.0 -DCMAKE_CXX_STANDARD=20 -DBUILD_SHARED_LIBS=OFF
cmake --build --preset mingw-debug --parallel
```

## Demo controls

- **Left / Right arrows:** move the orange paddle.
- **Escape:** close the window.
- You can also close the window using its normal close button.

A moving ball and controllable paddle demonstrate the SFML Graphics and Window modules, event processing, keyboard input and frame timing.

## Project layout

```text
.
├── .vscode/                 # Recommended VS Code extensions/settings
├── docs/                    # Configuration and troubleshooting notes
├── scripts/
│   ├── build.ps1
│   ├── check-environment.ps1
│   └── run.ps1
├── src/main.cpp             # SFML verification demo
├── .gitignore
├── CMakeLists.txt
└── CMakePresets.json
```

## Troubleshooting

### `g++` or `mingw32-make` is not recognized

Add the correct MinGW `bin` directory to Windows PATH, restart PowerShell/VS Code, then re-run the environment check. Use `where.exe g++` to verify which compiler is found first.

### CMake cannot find a make program

This branch uses the `MinGW Makefiles` generator, so `mingw32-make.exe` must be installed and on PATH. Do not select this preset from an MSVC-only terminal.

### Compiler changed or CMake reports a cached compiler mismatch

Close the build, delete `build/`, then run the build script again. Do not commit `build/` to Git.

### First build fails while cloning SFML

Check internet access, Git installation and any proxy/firewall restrictions. CMake FetchContent uses Git to retrieve <https://github.com/SFML/SFML>.

### Program starts but Windows reports a missing DLL

Use the default static build, or check that the selected shared-build DLLs are beside `SFMLStarter.exe`. The `-SharedLibraries OFF` option selects static linking.

### SFML 2 tutorial code does not compile

This branch is for SFML 3. SFML 3 changed several APIs, especially event handling. Use SFML 3 tutorials or switch to the `configurable` branch for an SFML 2.6.x compatibility project.

## Updating SFML safely

Change `-SfmlVersion` to a specific stable 3.x release tag, delete the relevant build directory, then rebuild. Prefer a fixed release tag rather than a moving branch name such as `master`.

## Official references

- SFML downloads/releases: <https://www.sfml-dev.org/download/>
- SFML 3 CMake project tutorial: <https://www.sfml-dev.org/tutorials/3.0/getting-started/cmake/>
- SFML source and releases: <https://github.com/SFML/SFML/releases>
- CMake downloads: <https://cmake.org/download/>
- CMake Presets manual: <https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html>

## GitHub housekeeping

The `.gitignore` excludes build output, downloaded dependencies, VS Code user state and local CMake user presets. Commit source/configuration/docs only. Do not commit MinGW, CMake, `.dll` files, or the `build/` directory.
