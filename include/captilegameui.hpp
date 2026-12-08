#pragma once

#include "ui.hpp"
/*======== SCORE ============================================================*/
/// @brief Displays the player's score.
class Score {
   private:
    Text scoreDisp;        //!< The player's current score.
    Text scoreChangeDisp;  //!< The change in points to be displayed when score
                           //!< changes
    double displayUntil;   ///! Timestamp to stop showing the score change text

   public:
    Score();
    void update(int newScore, int newScoreChange, double currentTime);

    void draw(double currentTime);
};
/*===========================================================================*/

/*%%%TILE%%%*/
struct Tile {
    Button button;
};
/*%%%%%%*/

/*%%%DRAWARGS%%%*/
struct GameHUDArgs : public DrawArgs {
    double timeleft;
    GameHUDArgs(double timeleft) : timeleft(timeleft) {};
};
/*%%%%%%*/

class Timer {
    Text timeDisp;        //!< The player's current score.
    Text timeChangeDisp;  //!< The change in points to be displayed when score
                           //!< changes
    double displayUntil;   ///! Timestamp to stop showing the score change text

   public:
    Timer();
    void update(int newScoreChange, double currentTime);

    void draw(double currentTime, double timeleft);
};

/*%%%GAME BOARD%%%*/
class CaptileGameHUD : public HUD {
   public:
    Tile tiles[5][5];
    Score score;
    Timer time;

    CaptileGameHUD();

    void draw(double currentTime, DrawArgs& args) override;
};
/*%%%%%%*/