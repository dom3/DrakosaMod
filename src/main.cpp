#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(TrackedGJBGL, GJBaseGameLayer) {
    struct Fields {
        bool m_player1Down;
        bool m_player2Down;
    };

    void handleButton(bool down, int button, bool isPlayer1) {
        if (!Mod::get()->getSettingValue<bool>("enabled")) {
            GJBaseGameLayer::handleButton(down, button, isPlayer1);
            return;
        }

        if (button == (int)PlayerButton::Jump) {
            if (isPlayer1) m_fields->m_player1Down = down;
            else m_fields->m_player2Down = down;
        }
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }
};

class $modify(PlayLayer) {
    void resetLevel() {
        if (!Mod::get()->getSettingValue<bool>("enabled")) {
            PlayLayer::resetLevel();
            return;
        }

        if (TrackedGJBGL* glayer = static_cast<TrackedGJBGL*>(static_cast<GJBaseGameLayer*>(this))) {
            glayer->m_fields->m_player1Down = false;
            glayer->m_fields->m_player2Down = false;
            m_player1->releaseAllButtons();
        }
        PlayLayer::resetLevel();
    }
};

class $modify(PlayerObject) {
    bool releaseButton(PlayerButton button) {
        if (!Mod::get()->getSettingValue<bool>("enabled"))
            return PlayerObject::releaseButton(button);

        if (button != PlayerButton::Jump) return PlayerObject::releaseButton(button);
        if (TrackedGJBGL* glayer = static_cast<TrackedGJBGL*>(m_gameLayer)) {
            if (!glayer->m_fields->m_player1Down && !glayer->m_fields->m_player2Down) {
                return PlayerObject::releaseButton(button);
            } else {
                return false;
            }
        }
        return PlayerObject::releaseButton(button);
    }
};