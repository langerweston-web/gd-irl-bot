// GD IRL Bot Link - Geode mod
// Talks to the Arduino piston bot over USB serial so the physical bot is
// synced to the game itself, not to you pressing a button at the right time.
//
//   Attempt starts (PlayLayer::init / resetLevel) -> sends "S"  bot plays the macro
//   Player dies / level resets                     -> sends "R"  bot stops, waits
//   Level complete                                 -> sends "C"  bot stops
//
// Windows only for now (Win32 serial). Port is a mod setting (default COM3).
// BLUETOOTH: pair the ESP32 ("GD-IRL-Bot") in Windows Bluetooth settings.
// Windows gives it a virtual COM port (check Device Manager > Ports, or
// Bluetooth settings > More devices > your bot - use the OUTGOING port).
// Put that COM number in the mod settings - nothing else changes, this mod
// just opens a COM port either way. USB COM port still works too.
//
// PLAY FROM THE MOD (in a level):
//   F9  = play the macro now ('P')     F10 = 20 CPS spam test ('X')
//   F11 = stop ('R')                   F8  = test pistons 1-2-3 in order
// Build: install the Geode SDK + CLI, then run `geode build` in this folder.
// NOTE: Geode/GD class signatures change between game updates - if a hook
// below fails to compile after a GD update, check the current PlayLayer
// bindings in the Geode docs for the renamed function. The serial side
// and the S/R/C protocol stay the same.

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <windows.h>

using namespace geode::prelude;

namespace {
    HANDLE g_serial = INVALID_HANDLE_VALUE;
    std::string g_openPort;   // which COM port g_serial is currently open on
    bool g_hardMode = false;  // current level's mode

    // ---- TWO LINK MODES ----
    // HARD levels (10 stars / Demon, or you force "wired") -> WIRED port, profile 'W'
    // EASY levels (everything else, or you force "bluetooth") -> BLUETOOTH port, profile 'B'
    // Setting "link-mode": "auto" (default, picks per level), "wired", or "bluetooth".
    bool levelIsHard(GJGameLevel* level) {
        if (!level) return false;
        // m_stars is 10 for every Demon and for the hardest Insanes - a good
        // enough line for "timing actually matters here". Adjust if you want
        // the line somewhere else.
        return level->m_stars >= 10 || level->m_demon > 0;
    }

    bool openSerialFor(const std::string& port) {
        if (g_serial != INVALID_HANDLE_VALUE && g_openPort == port) return true;
        if (g_serial != INVALID_HANDLE_VALUE) { CloseHandle(g_serial); g_serial = INVALID_HANDLE_VALUE; }
        if (!Mod::get()->getSettingValue<bool>("enabled")) return false;

        std::string path = "\\\\.\\" + port;
        g_serial = CreateFileA(path.c_str(), GENERIC_WRITE, 0, nullptr,
                               OPEN_EXISTING, 0, nullptr);
        if (g_serial == INVALID_HANDLE_VALUE) {
            log::warn("GD IRL Bot: could not open {} - wired: is it plugged in? bluetooth: is it paired/awake?", port);
            return false;
        }
        DCB dcb{}; dcb.DCBlength = sizeof(dcb);
        GetCommState(g_serial, &dcb);
        dcb.BaudRate = 115200; dcb.ByteSize = 8; dcb.StopBits = ONESTOPBIT; dcb.Parity = NOPARITY;
        SetCommState(g_serial, &dcb);
        g_openPort = port;
        log::info("GD IRL Bot: connected on {} ({})", port, g_hardMode ? "HARD/wired" : "EASY/bluetooth");
        return true;
    }

    bool openSerial() { // for commands outside a level (hotkeys) - keep whatever port is open, else wired
        if (g_serial != INVALID_HANDLE_VALUE) return true;
        return openSerialFor(Mod::get()->getSettingValue<std::string>("wired-com-port"));
    }

    void sendCmd(char cmd) {
        if (!openSerial()) return;
        DWORD written = 0;
        WriteFile(g_serial, &cmd, 1, &written, nullptr);
        log::debug("GD IRL Bot: sent '{}'", cmd);
    }

    // Pick the mode + port for this level, open it, and tell the bot its profile.
    void setupLinkForLevel(GJGameLevel* level) {
        auto mode = Mod::get()->getSettingValue<std::string>("link-mode");
        g_hardMode = (mode == "wired") || (mode == "auto" && levelIsHard(level));
        auto port = Mod::get()->getSettingValue<std::string>(g_hardMode ? "wired-com-port" : "bluetooth-com-port");
        if (openSerialFor(port)) sendCmd(g_hardMode ? 'W' : 'B');
    }
}

class $modify(IRLPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        // In-mod bot controls (see header). Standard cocos2d keyboard listener.
        auto listener = cocos2d::CCEventListenerKeyboard::create();
        listener->onKeyPressed = [](cocos2d::EventKeyboard::KeyCode code, cocos2d::Event*) {
            using Key = cocos2d::EventKeyboard::KeyCode;
            if (code == Key::KEY_F6)  sendCmd('W'); // force HARD (wired) profile on the bot
            else if (code == Key::KEY_F7) sendCmd('B'); // force EASY (bluetooth) profile on the bot
            else if (code == Key::KEY_F9)  sendCmd('P');
            else if (code == Key::KEY_F10) sendCmd('X');
            else if (code == Key::KEY_F11) sendCmd('R');
            else if (code == Key::KEY_F8) { sendCmd('1'); sendCmd('2'); sendCmd('3'); }
        };
        cocos2d::Director::getInstance()->getEventDispatcher()
            ->addEventListenerWithSceneGraphPriority(listener, this);

        setupLinkForLevel(level); // wired for hard, bluetooth for easy (or your forced setting)
        sendCmd('S'); // attempt 1 starts
        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        sendCmd('S'); // every retry = a fresh, synced bot run
    }

    void levelComplete() {
        PlayLayer::levelComplete();
        sendCmd('C');
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        PlayLayer::destroyPlayer(player, object);
        sendCmd('R'); // died - stop the pistons before they keep smacking a dead run
    }
};
