# Scheme #3 — Variant 16 (Ready-to-use)

This repository contains a ready project for **Scheme №3, Variant 16**.
It includes a simple hardcoded multithreaded simulation that prints actions in order
according to the assignment. Everything is prepared so you can upload to GitHub
or build locally.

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

## GitHub upload (fast steps)
1. Create a new empty repo on GitHub (e.g. `project-scheme3`).
2. In the project root run:
```bash
git init
git add .
git commit -m "Initial commit (Scheme 3, Variant 16)"
git remote add origin https://github.com/USERNAME/project-scheme3.git
git branch -M main
git push -u origin main
```
Replace `USERNAME` with your GitHub username.

## Notes
- The code is intentionally *hardcoded* for the variant. The main thread does not execute actions,
  only worker threads do. The program prints "Обчислення розпочато." at the start and "Обчислення завершено." at the end.
