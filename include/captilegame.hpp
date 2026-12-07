#pragma once

#include "entity.hpp"
#include "light.hpp"
#include "camera.hpp"

/// @brief Crystals for the cave.
class Crystals : public Object{
    public:
    Crystals() : Object("crystals", shaderRegistry.phongShader.get(), "crystals"){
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
#define REROLL_RATIO /*1 in */ 12  // How likely a tile is to reroll its value.
#define randInt(min, max) (rand() % (max - min + 1) + min)
#define randChance(chance) ((rand() % chance) == 0)
#define isBlank(i) (i < 0)
#define REFRESH_DELAY 0.75

class CaptileGame : public Scene {
    /*======== MEMBER VARIABLES =============================================*/
   private:
    int8_t board[5][5]{BLANK};  //!< The internal representation of the board.

    int numBombs = 0;  //<! Tracks the number of bombs on the board.
    int score = 0;     //!< Score
    double timer;      //!< Game timer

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
