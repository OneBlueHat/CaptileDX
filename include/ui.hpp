#pragma once

/*========  HEADERS  ========================================================*/
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "imgui.h"
/*===========================================================================*/

/*======== FONT STRUCT ======================================================*/
// This struct is responsible for loading and storing fonts in the .ttf format
struct {
    ImFont* scoreDisplay;
    ImFont* scoreChangeDisplay;
} fonts;
/*===========================================================================*/

/*======== TEXT =============================================================*/
/// @brief Represents displayable text.
struct Text {
    /// @brief Text to be displayed onscreen
    std::string text;
    /// @brief Where text should be positioned onscreen.
    ImVec2 position;
    /// @brief Text color
    /// @note This uses ImVec4, not glm::vec4.
    ImVec4 color;
};
/*===========================================================================*/

/*======== BUTTON ===========================================================*/
/// @brief Represents a clickable button
struct Button {
    std::string id; //!< A unique ID Imgui uses to identify this button

    std::string label; //!< The text to be displayed on the button

    ImVec2 position; //!< Where the top-left corner of the button is positioned

    ImVec2 size; //!< The size of the button

    ImVec4 color; //!< The background color of the button.
                  //!< @note This uses ImVec4, not glm::vec4.

    std::function<void()> onClick; //!< The function to run when clicked.
                                   //!< @attention It's highly advised to not
                                   //!< use callback functions here. Instead,
                                   //!< fire an event to EventQueue
};
/*===========================================================================*/

/*======== SCORE ============================================================*/
/// @brief Displays the player's score.
class Score {
   private:
    Text scoreDisp;  //!< The player's current score.
    Text scoreChangeDisp; //!< The change in points to be displayed when score
                          //!< changes
    double displayUntil; ///! Timestamp to stop showing the score change text

   public:
    Score();
    void update(int newScore, int newScoreChange, double currentTime);

    void draw(double currentTime);
};
/*===========================================================================*/

/// @brief In order to pass any amount and any kind of argument to a function,
/// we have to use this struct, which can then be downcasted into every HUD element.
/// This is really ugly, but I really don't know of a better way.
struct DrawArgs {};

/// @brief A HUD belongs to a Scene and acts as the Scene's interface displayer
/// Each scene has its own unique HUD dictating how it is drawn.
class HUD {
   public:
    virtual void draw(double currentTime, DrawArgs& args) = 0;
};
