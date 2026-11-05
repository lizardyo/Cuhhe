/**
 * ReSkate Memory & CPU Optimizer Plugin
 * Target Game: EA's skate. (Frostbite Engine)
 * Framework: ReSkate Plugin Architecture
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>
#include <thread>
#include <chrono>
#include <atomic>
#include <string>
#include <vector>
#include "MemoryOptimizer.h"

#pragma comment(lib, "psapi.lib")

namespace ReSkateOptimizer {

    std::atomic<bool> g_bRunning{ true };
    std::thread g_WorkerThread;
    uint32_t g_TrimIntervalMs = 30000; // Trim memory every 30 seconds

    // Trims unreferenced working set pages back to Windows
    void TrimProcessMemory() {
        HANDLE hProcess = GetCurrentProcess();
        PROCESS_MEMORY_COUNTERS_EX pmc;

        if (GetProcessMemoryInfo(hProcess, (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
            SIZE_T beforeMb = pmc.WorkingSetSize / (1024 * 1024);
            
            // EmptyWorkingSet releases dormant/freed chunk pages
            EmptyWorkingSet(hProcess);

            if (GetProcessMemoryInfo(hProcess, (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
                SIZE_T afterMb = pmc.WorkingSetSize / (1024 * 1024);
                if (beforeMb > afterMb) {
                    char logBuf[256];
                    snprintf(logBuf, sizeof(logBuf), 
                        "[ReSkate-Optimizer] Freed Working Set from %zu MB -> %zu MB (Reclaimed %zu MB)\n",
                        beforeMb, afterMb, (beforeMb - afterMb));
                    OutputDebugStringA(logBuf);
                }
            }
        }
    }

    void WorkerLoop() {
        OutputDebugStringA("[ReSkate-Optimizer] Background worker initialized.\n");
        // Wait 8 seconds for Skate.exe to complete core initialization
        std::this_thread::sleep_for(std::chrono::seconds(8));
        TrimProcessMemory();

        while (g_bRunning.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(g_TrimIntervalMs));
            if (!g_bRunning.load()) break;
            TrimProcessMemory();
        }
    }

    void Initialize() {
        g_WorkerThread = std::thread(WorkerLoop);
        g_WorkerThread.detach();
    }

    void Shutdown() {
        g_bRunning.store(false);
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        ReSkateOptimizer::Initialize();
        break;
    case DLL_PROCESS_DETACH:
        ReSkateOptimizer::Shutdown();
        break;
    }
    return TRUE;
}
