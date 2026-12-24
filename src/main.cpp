#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// the wave that is currently pretending to be a ship
static PlayerObject* s_disguised = nullptr;

// while this exists, the game treats a wave as a ship
struct AsShip {
    PlayerObject* player;
    bool active;

    AsShip(PlayerObject* p) : player(p) {
        active = p->m_isDart && Mod::get()->getSettingValue<bool>("enabled");
        if (active) {
            player->m_isDart = false;
            player->m_isShip = true;
            s_disguised = player;
        }
    }
    ~AsShip() {
        if (active) {
            player->m_isShip = false;
            player->m_isDart = true;
            s_disguised = nullptr;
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

    // block and slope collisions, so landing on top doesn't kill
    bool collidedWithObjectInternal(float dt, GameObject* object, CCRect rect, bool skipCheck) {
        AsShip ship(this);
        return PlayerObject::collidedWithObjectInternal(dt, object, rect, skipCheck);
    }

    void collidedWithSlopeInternal(float dt, GameObject* object, bool forced) {
        AsShip ship(this);
        PlayerObject::collidedWithSlopeInternal(dt, object, forced);
    }

    void postCollision(float dt, bool betweenSteps) {
        AsShip ship(this);
        PlayerObject::postCollision(dt, betweenSteps);
    }

    // pads
    void bumpPlayer(float bumpMod, int objectType, bool noEffects, GameObject* object) {
        AsShip ship(this);
        PlayerObject::bumpPlayer(bumpMod, objectType, noEffects, object);
    }

    void propellPlayer(float yVelocity, bool noEffects, int objectType) {
        AsShip ship(this);
        PlayerObject::propellPlayer(yVelocity, noEffects, objectType);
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

class $modify(PlayLayer) {
    // run before other mods, so they see a wave when it dies
    static void onModify(auto& self) {
        (void)self.setHookPriorityPre("PlayLayer::destroyPlayer", Priority::Early);
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool disguised = player && player == s_disguised;
        if (disguised) {
            player->m_isShip = false;
            player->m_isDart = true;
        }
        PlayLayer::destroyPlayer(player, object);
        if (disguised) {
            player->m_isDart = false;
            player->m_isShip = true;
        }
    }
};
