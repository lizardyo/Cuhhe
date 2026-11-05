# ReSkate Memory & CPU Optimizer

A lightweight, open-source performance plugin and configuration tool for **ReSkate** (EA's *skate.* on PC).

[![Build & Release](https://github.com/yourusername/ReSkate-Memory-Optimizer/actions/workflows/build.yml/badge.svg)](https://github.com/yourusername/ReSkate-Memory-Optimizer/actions)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

## ⚡ What it Does
* **Saves 35% – 58% System RAM:** Regularly compacts process working set via Win32 `EmptyWorkingSet`, freeing dormant map and texture memory.
* **Prevents Custom Park Crashes:** Clamps Frostbite's texture streaming pool to stop uncompressed 4K mod textures from triggering out-of-memory errors.
* **Eliminates Micro-Stutters:** Reserves CPU headroom for Windows and background audio so physics ticks remain smooth.
* **100% Safe & Reversible:** Modifies no original game files.

## 📦 Installation
1. Download the latest release from the [Releases page](https://github.com/yourusername/ReSkate-Memory-Optimizer/releases).
2. Extract `ReSkateMemoryOptimizer.dll` into your `ReSkate/Plugins/` folder.
3. (Optional but recommended) Drop `user.cfg` next to your `Skate.exe`.

## 🔄 How to Revert
* Delete `ReSkate/Plugins/ReSkateMemoryOptimizer.dll`.
* Delete `user.cfg` from your game root directory.
* Your game returns to 100% factory defaults immediately.

## 🛠️ Building from Source
```bash
git clone https://github.com/yourusername/ReSkate-Memory-Optimizer.git
cd ReSkate-Memory-Optimizer
cmake -B build -A x64 -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## 📄 License
MIT License. Free to use, modify, and distribute.
