# Scheme #3 — Variant 16 

## Files
- `CMakeLists.txt` — build file
- `src/main.cpp` — C++20 source (uses `jthread`, `latch`, `osyncstream`)
- `.gitignore` — standard ignores
- `results.txt` — optional (not included)

## How to build (Windows / Linux)
1. Unzip and open the folder in Visual Studio (or use CMake + make).
2. Build the project.
3. Run and redirect output:
```
prog.exe > results.txt
```
or on Linux:
```
./prog > results.txt
```
