// Applies the official RetroAchievements compatibility patch to data.win on the device
// (see RaPatch.cpp). Used once, before the game is loaded.
#ifndef GMR_NET_RAPATCH_H
#define GMR_NET_RAPATCH_H

#include <string>

namespace ra {

// The patcher's state, so the menu can show it while a run is in progress.
enum PatchState { PATCH_IDLE, PATCH_RUNNING, PATCH_DONE, PATCH_ERROR };
struct PatchStatus {
    PatchState state = PATCH_IDLE;
    int percent = 0;      // of the download + apply steps
    std::string detail;   // the error, when there is one
};

// A thread-safe snapshot of the last run (status()).
PatchStatus status();

// Returns true when data.win was patched by this call. Already-patched files and games other
// than Undertale return false and are not modified. Sets status() along the way.
bool ensurePatched(const std::string& dataPath);

}  // namespace ra

#endif
