#pragma once
#include <windows.h>
#include <cstdint>

namespace ReSkateOptimizer {
    void Initialize();
    void Shutdown();
    void TrimProcessMemory();
    void WorkerLoop();
}
