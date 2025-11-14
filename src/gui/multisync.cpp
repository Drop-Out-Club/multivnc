#include "multisync.h"

void MultiSyncManager::SetMaster(Session* master) {
    masterSession = master;
}

void MultiSyncManager::SetSlaves(const std::vector<Session*>& slaves) {
    slaveSessions = slaves;
}

void MultiSyncManager::ForwardMouse(int x, int y, int buttonMask) {
    for (Session* slave : slaveSessions) {
        if (!slave || !slave->IsConnected()) continue;
        int sx = x * slave->GetWidth() / masterSession->GetWidth();
        int sy = y * slave->GetHeight() / masterSession->GetHeight();
        slave->SendPointerEvent(buttonMask, sx, sy);
    }
}

void MultiSyncManager::ForwardKey(int keycode, bool down) {
    for (Session* slave : slaveSessions) {
        if (!slave || !slave->IsConnected()) continue;
        int keysym = slave->MapKeycode(keycode); // reuse existing mapping
        slave->SendKeyEvent(keysym, down);
    }
}
