# Beginner branch configuration reference

The beginner branch intentionally keeps the number of moving parts small.

| Setting | Default | How to change | Notes |
|---|---|---|---|
| SFML tag | `3.1.0` | `-SfmlVersion 3.1.0` | SFML 3.x tags only |
| C++ standard | `17` | `-CppStandard 20` | Accepted: 17, 20, 23 |
| Compiler | MinGW GCC from PATH | change PATH | `g++` and `mingw32-make` must match |
| Generator | MinGW Makefiles | fixed | Use configurable branch for Ninja/MSVC |
| Build type | Debug | `-Configuration Release` | Debug or Release |
| Linkage | Static | `-SharedLibraries ON` | Static is easiest to redistribute |
| SFML modules | Graphics | edit CMake for advanced use | Audio/Network are disabled for a smaller build |

## Keep local preferences private

For advanced CMake users, create a local `CMakeUserPresets.json` (already ignored by Git) rather than changing shared presets. It can inherit a shared configure preset and override cache variables. The build script parameters are simpler for beginners.
