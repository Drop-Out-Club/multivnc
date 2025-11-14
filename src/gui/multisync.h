#pragma once
#include <vector>
#include "Session.h" // existing session class

class MultiSyncManager {
public:
    void SetMaster(Session* master);
    void SetSlaves(const std::vector<Session*>& slaves);
    void ForwardMouse(int x, int y, int buttonMask);
    void ForwardKey(int keycode, bool down);

private:
    Session* masterSession = nullptr;
    std::vector<Session*> slaveSessions;
};

