#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(WavePlayer, PlayerObject) {
    struct Fields {
        CCPoint lastPoint;
    };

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

        // add trail points along the way so the trail curves too
        if (m_waveTrail && ccpDistance(m_fields->lastPoint, this->getPosition()) > 5.f) {
            m_fields->lastPoint = this->getPosition();
            m_waveTrail->addPoint(m_fields->lastPoint);
        }
    }
};
