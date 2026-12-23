#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

// while this exists, the game treats a wave as a ship
struct AsShip {
    PlayerObject* player;
    bool active;

    AsShip(PlayerObject* p) : player(p) {
        active = p->m_isDart && Mod::get()->getSettingValue<bool>("enabled");
        if (active) {
            player->m_isDart = false;
            player->m_isShip = true;
        }
    }
    ~AsShip() {
        if (active) {
            player->m_isShip = false;
            player->m_isDart = true;
        }
    }
};

class $modify(WavePlayer, PlayerObject) {
    struct Fields {
        CCPoint lastPoint;
    };

    void update(float dt) {
        {
            AsShip ship(this);
            PlayerObject::update(dt);
        }
        // add trail points along the way so the trail curves too
        if (m_isDart && m_waveTrail && Mod::get()->getSettingValue<bool>("enabled") &&
            ccpDistance(m_fields->lastPoint, this->getPosition()) > 5.f) {
            m_fields->lastPoint = this->getPosition();
            m_waveTrail->addPoint(m_fields->lastPoint);
        }
    }

    void updateJump(float dt) {
        AsShip ship(this);
        PlayerObject::updateJump(dt);
    }

    bool pushButton(PlayerButton button) {
        AsShip ship(this);
        return PlayerObject::pushButton(button);
    }

    bool releaseButton(PlayerButton button) {
        AsShip ship(this);
        return PlayerObject::releaseButton(button);
    }
};
