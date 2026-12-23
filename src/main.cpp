#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(PlayerObject) {
    void updateJump(float dt) {
        if (!m_isDart || !Mod::get()->getSettingValue<bool>("enabled")) {
            return PlayerObject::updateJump(dt);
        }

        // use the ship's flying physics, then turn back into a wave
        m_isDart = false;
        m_isShip = true;
        PlayerObject::updateJump(dt);
        m_isShip = false;
        m_isDart = true;
    }
};
