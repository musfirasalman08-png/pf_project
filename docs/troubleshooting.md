# Troubleshooting

## `cmake` is not recognized

Install CMake and enable its PATH option, then open a new PowerShell window.

## `g++` and `mingw32-make` come from different installations

Run `where.exe g++` and `where.exe mingw32-make`. Put the intended MinGW `bin` folder first in PATH, or remove stale MinGW entries. Then delete `build/` and configure again.

## CMake reports that the generator cannot find make

Install the MinGW-w64 make executable for the same environment as GCC. This branch expects the command `mingw32-make`.

## The first build fails during FetchContent

Check internet access and Git. If a clone was left incomplete, delete `build/_deps/sfml-*` and retry; if the cache remains inconsistent, delete all of `build/`.

## The executable cannot find an SFML DLL

The default is static linkage. Rebuild with `-SharedLibraries OFF`. For shared linkage, check that CMake copied runtime dependencies beside `SFMLStarter.exe`.

## CMake cache/compiler mismatch

Delete `build/` whenever you change compiler distributions, compiler paths or generators. One build directory must not be reused with another toolchain.
