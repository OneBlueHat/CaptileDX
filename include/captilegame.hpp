#pragma once

#include "camera.hpp"
#include "entity.hpp"
#include "events.h"
#include "light.hpp"
#include "object.hpp"

/// @brief An Object that accelerates and decelerates its rotation in response to score and bomb events.
class AnimatedObj : public Object {
   protected:
    float speedMultiplier = 1.0f;
    float targetMultiplier = 1.0f;
    double actionTimer = 0.0;

    static constexpr double ACTION_DURATION = 2.5;
    static constexpr double BOMB_REACTION_DURATION = 0.45;
    static constexpr float BOMB_REACTION_MULTIPLIER = 0.2f;
    static constexpr float BASE_SPIN_SPEED = 20.0f;  // Degrees per second
    static constexpr float ACCEL_RATE = 6.0f;        // Smoothing factor for speed interpolation

    virtual void onCreate(Scene& scene) override;

    void setMultiplier(double frameDelta) {
        if (actionTimer > 0.0) {
            actionTimer -= frameDelta;
            if (actionTimer <= 0.0) {
                actionTimer = 0.0;
                targetMultiplier = 1.0f;
            }
        }

        // Smoothly accelerate toward the current event response, then return to baseline.
        float blend = 1.0f - std::exp(-ACCEL_RATE * static_cast<float>(frameDelta));
        speedMultiplier += (targetMultiplier - speedMultiplier) * blend;
    }

   public:
    using Object::Object;

    virtual void logic(double currentTime, double frameDelta) override = 0;
};

/// @brief Crystals for the cave.
class Crystals : public Object {
   public:
    Crystals() : Object("crystals", shaderRegistry.phongShader.get(), "crystals") {
        setShininess(150);
    }
};

class Rowboat : public Object {
   public:
    Rowboat();
};

class Cave : public Object {
   public:
    Cave();
};

class Water : public Object {
   public:
    Water();
};

class Clownfish : public AnimatedObj {
    float deg = 0;

   public:
   bool back;
    Clownfish();

    void logic(double currentTime, double frameDelta) override {
        setMultiplier(frameDelta);
        if (getAbsPos().x > 0.5)
            back = true;
        if (getAbsPos().x < -0.5)
            back = false;

        // Apply event-controlled speed to the object's horizontal motion.
        moveAlong(glm::vec3(1.0f, 0.0f, 0.0f), ((back) ? -0.5 : 0.5) * speedMultiplier * static_cast<float>(frameDelta));
    }
};

class Turtle : public AnimatedObj {

   public:
    Turtle();

    void onCreate(Scene& scene) override {
        AnimatedObj::onCreate(scene);

        scene.createChild<Clownfish>(selfHandle());
    }

    void logic(double currentTime, double frameDelta) override {
        setMultiplier(frameDelta);
        resetTransform();
        // Apply rotation around the Y-axis scaled by the current speedMultiplier
        matRotate(20 * speedMultiplier * static_cast<float>(currentTime), glm::normalize(glm::vec3({0.0, 0.0, 1.0})));
        matTranslate({0.0f, 1.8f, 0.0f});


    }
};

class UtahTeapot : public AnimatedObj {

   public:
    UtahTeapot();

    void logic(double currentTime, double frameDelta) override {
        setMultiplier(frameDelta);
        resetTransform();
        // Apply rotation around the Y-axis scaled by the current speedMultiplier

        matRotate(20 * speedMultiplier * static_cast<float>(currentTime), glm::normalize(glm::vec3({0.0, 0.0, 1.0})));
        matTranslate({0.0f, 1.4f, 0.0f});

    }
};

class Sphere2 : public AnimatedObj {
    bool back = true;

   public:
    Sphere2();

    void onCreate(Scene& scene) override {
        AnimatedObj::onCreate(scene);

        scene.createChild<Turtle>(selfHandle());
    }

    void logic(double currentTime, double frameDelta) override {
        setMultiplier(frameDelta);
        if (getAbsPos().x > 0.5)
            back = true;
        if (getAbsPos().x < -0.5)
            back = false;

        // Apply event-controlled speed to the object's horizontal motion.
        moveAlong(glm::vec3(1.0f, 0.0f, 0.0f), ((back) ? -0.5 : 0.5) * speedMultiplier * static_cast<float>(frameDelta)/6.665f);
    }
};

class Sphere1 : public AnimatedObj {
    bool back = false;

   public:
    Sphere1();

    void onCreate(Scene& scene) override {
        AnimatedObj::onCreate(scene);

        scene.createChild<UtahTeapot>(selfHandle());
    }

    void logic(double currentTime, double frameDelta) override {
        setMultiplier(frameDelta);
        if (getAbsPos().x > 0.5)
            back = true;
        if (getAbsPos().x < -0.5)
            back = false;

        // Apply event-controlled speed to the object's horizontal motion.
        moveAlong(glm::vec3(1.0f, 0.0f, 0.0f), ((back) ? -0.5 : 0.5) * speedMultiplier * static_cast<float>(frameDelta)/6.665f);
    }
};



class DragonEgg : public AnimatedObj {
   public:
    DragonEgg();

    void onCreate(Scene& scene) override {
        AnimatedObj::onCreate(scene);

        scene.createChild<Sphere1>(selfHandle());
        scene.createChild<Sphere2>(selfHandle());
    }

    void logic(double currentTime, double frameDelta) override {
        setMultiplier(frameDelta);
        // Apply event-controlled speed to the egg's rotation.
        rotate(BASE_SPIN_SPEED * speedMultiplier * static_cast<float>(frameDelta), glm::vec3(0.0f, 1.0f, 0.0f));
    }
};

#define BLANK -1
#define NUM_BLANKS 4
#define BOMB 10
#define MAX_BOMBS 3
#define TIME 60.0
#define BOMB_RATIO /*1 in */ 16   // How likely a tile is to roll a bomb.
#define BOMB_SCORE_PENALTY 5000   // How many points the player loses for bombs.
#define BOMB_TIME_PENALTY 3.0     // How much time the player loses for bombs (s).
#define REROLL_RATIO /*1 in */ 6  // How likely a tile is to reroll its value.
#define isBlank(i) (i < 0)
#define REFRESH_DELAY 0.5

int randInt(int min, int max);
bool randChance(int chance);

class CaptileGame : public Scene {
    /*======== MEMBER VARIABLES =============================================*/
   private:
    int8_t board[5][5]{BLANK};  //!< The internal representation of the board.

    int numBombs = 0;     //<! Tracks the number of bombs on the board.
    int score = 0;        //!< Score
    double timer = TIME;  //!< Game timer

    double refreshTimer = REFRESH_DELAY;

    bool flag_pressed;  //!< Should we ignore future click events?

    bool flag_started = false; //!< Has the game started?

   public:
    Camera cam;
    PointLight l;
    /*=======================================================================*/

    /*======== MEMBER FUNCTIONS =============================================*/
   private:
    int captureTile(int8_t* tile);

   public:
    CaptileGame(std::shared_ptr<AudioEngine> audio);
    ~CaptileGame();

    void createBG();

    void randomize();
    void handleClick(const EventClick& ev);

    void rollTile(int8_t* tile);
    const std::string& getTileChar(int column, int row);

    void drawHud(double time);

    /// @brief This function captures tiles and scores them. It also handles
    /// if a bomb was captured.
    /// @param startColumn The column of the epicenter tile.
    /// @param startRow The row of the epicenter tile.
    void scoreTiles(int startColumn, int startRow);

    void scoreSound(const EventScore& ev);
    void bombSound();
    void music();

    void myLogic(double time, double delta) override;
};
/*===========================================================================*/
