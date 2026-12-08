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
    static constexpr float BASE_SPIN_SPEED = 20.0f;  // Degrees per second
    static constexpr float ACCEL_RATE = 6.0f;        // Smoothing factor for speed interpolation

    void onCreate(Scene& scene) override;

   public:
    using Object::Object;

    void logic(double currentTime, double frameDelta) override;
};

/// @brief Crystals for the cave.
class Crystals : public AnimatedObj {
   public:
    Crystals() : AnimatedObj("crystals", shaderRegistry.phongShader.get(), "crystals") {
        setShininess(150);
    };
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
#define REFRESH_DELAY 0.75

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