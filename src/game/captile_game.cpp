/*======== HEADERS ==========================================================*/
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <algorithm>
#include <cmath>
#include <glm/gtc/quaternion.hpp>
#include <iostream>
#include <random>

#include "model_registry.hpp"
#include "texture_registry.hpp"
#include "shader.hpp"
#include "audioengine.hpp"
#include "object.hpp"
#include "captilegame.hpp"
#include "captilegameui.hpp"
#include "entity.hpp"
#include "events.h"
#include "ui.hpp"
/*===========================================================================*/

namespace {
std::mt19937 randomGenerator{std::random_device{}()};
}

int randInt(int min, int max) {
    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(randomGenerator);
}

bool randChance(int chance) {
    if (chance <= 0) return false;

    std::uniform_int_distribution<int> distribution(1, chance);
    return distribution(randomGenerator) == 1;
}

/*======== ANIMATED OBJ: ON CREATE ==========================================*/
void AnimatedObj::onCreate(Scene& scene) {
    Object::onCreate(scene);

    subscribeEvent<EventScore>(SCORE, [this](const EventScore& ev) {
        float newTarget = 1.0f;
        switch (ev.size) {
            case EventScore::SMALL:
                newTarget = 1.25f;
                break;
            case EventScore::MEDIUM:
                newTarget = 1.50f;
                break;
            case EventScore::BIG:
                newTarget = 7.0f;
                break;
            case EventScore::HUGE:
                newTarget = 12.0f;
                break;
        }

        // Larger scores make it spin faster; smaller scores never make it spin slower.
        targetMultiplier = std::max(targetMultiplier, newTarget);
        actionTimer = ACTION_DURATION;
    });

    subscribeEvent<EventBomb>(CAPBOMB, [this](const EventBomb&) {
        targetMultiplier = 1.0f;
        actionTimer = 0.0;
    });
}
/*===========================================================================*/

/*======== SCENE OBJECT CONSTRUCTORS ========================================*/
Rowboat::Rowboat() : Object("Rowboat", "boat", shaderRegistry.phongShader.get(), "boat") {
    // Blender (-5.0249, -0.33578, -0.09679) -> Y-up (-5.0249, -0.09679, 0.33578)
    setPos(glm::vec3(-5.0249f, -0.09679f, 0.33578f));
    // Blender quat (w=0.562, x=0.562, y=0.429, z=0.429) converted from Z-up to Y-up
    rotate(glm::normalize(glm::quat(0.700824f, -0.094056f, -0.094056f, -0.700824f)));
}

Cave::Cave() : Object("Cave", "cave", shaderRegistry.phongShader.get(), "cave") {
    // Blender (0, 9.3728, 0) -> Y-up (0, 0, -9.3728)
    setPos(glm::vec3(0.0f, 0.0f, -9.3728f));
    setColor(0.22f, 0.13f, 0.07f);
}

Water::Water() : Object("Water", "water", shaderRegistry.phongShader.get(), "") {
    // Blender (0, 9.3728, 0) -> Y-up (0, 0, -9.3728)
    setPos(glm::vec3(0.0f, 0.0f, -9.3728f));
    setColor(0.10f, 0.35f, 0.75f);
}

DragonEgg::DragonEgg() : AnimatedObj("DragonEgg", "egg", shaderRegistry.phongShader.get(), "egg") {
    // Blender (0, 0, 0.62841) -> Y-up (0, 0.62841, 0)
    setPos(glm::vec3(0.0f, 0.62841f, 0.0f));
    scale(6.665f);
}

Sphere1::Sphere1() : AnimatedObj("Sphere1", "orb", shaderRegistry.phongShader.get(), "") {
    // Blender (0, 2.15952, 1.65058) -> Y-up (0, 1.65058, -2.15952)
    setPos(glm::vec3(0.0f, 1.65058f/6.665f, 2.15952f/6.665f));
    scale(0.297f*1/6.665f);
    setColor(0.07f, 0.07f, 0.11f);
}

Sphere2::Sphere2() : AnimatedObj("Sphere2", "orb", shaderRegistry.phongShader.get(), "") {
    // Blender (0, 2.15952, 1.65058) -> Y-up (0, 1.65058, -2.15952)
    setPos(glm::vec3(0.0f, 1.65058f/6.665f, -2.15952f/6.665f));
    scale(0.297f*1/6.665f);
    setColor(0.12f, 0.05f, 0.08f);
}

UtahTeapot::UtahTeapot() : AnimatedObj("UtahTeapot", "teapot", shaderRegistry.phongShader.get(), "") {
    scale(0.0613f);
    setColor(0.85f, 0.85f, 0.08f);
    setShininess(200.0f);
}

Turtle::Turtle() : AnimatedObj("Turtle", "turtle", shaderRegistry.phongShader.get(), "turtle") {}

Clownfish::Clownfish() : AnimatedObj("Clownfish", "clownfish", shaderRegistry.phongShader.get(), "clownfish") {}
/*===========================================================================*/

/*======== CAPTURE TILE =====================================================*/
int CaptileGame::captureTile(int8_t* tile) {
    int val = *tile;
    *tile = BLANK;
    if (val == BOMB) numBombs--;
    return val;
}
/*===========================================================================*/

/*======== CAPTILE GAME: CONSTRUCTOR ========================================*/
CaptileGame::CaptileGame(std::shared_ptr<AudioEngine> audio) : Scene(audio) {
    hud = new CaptileGameHUD();

    subscribeEvent<EventClick>(CLICK, [this](const EventClick& ev) {
        this->handleClick(ev);
    });

    audio->registerEffect("bomb", "assets/snd/bomb.mp3", 6);
    audio->registerEffect("score_small", "assets/snd/score-small.wav", 6);
    audio->registerEffect("score_medium", "assets/snd/score.wav", 6);
    // I don't know why. I don't want to know why. I shouldn't have to wonder
    // why. But for some ungodly reason, miniaudio hates THIS SOUND EFFECT
    // SPECIFICALLY when it's a .WAV file and refuses to play it.
    audio->registerEffect("score_big", "assets/snd/score-big.mp3", 6);
    audio->registerEffect("score_huge", "assets/snd/score-huge.wav", 6);
    audio->registerEffect("game_end", "assets/snd/end.wav", 1);

    audio->registerEffect("music", "assets/snd/pioneers.mp3", 1);
    createBG();
    subscribeEvent<EventScore>(SCORE, [this](const EventScore& ev) {
        switch (ev.size) {
            case EventScore::SMALL:
                this->_audioEngine->playEffect("score_small");
                break;
            case EventScore::MEDIUM:
                this->_audioEngine->playEffect("score_medium");
                break;
            case EventScore::BIG:
                this->_audioEngine->playEffect("score_big");
                break;
            case EventScore::HUGE:
                this->_audioEngine->playEffect("score_huge");
                break;
        }
    });

    subscribeEvent<EventBomb>(CAPBOMB, [this](const EventBomb& ev){
        this->_audioEngine->playEffect("bomb");
    });
}
/*===========================================================================*/

void CaptileGame::createBG() {
    modelRegistry.registerModel("crystals", "assets/mdl/crystals.obj");
    textureRegistry.registerTexture("crystals", "assets/tex/crystal-cluster_body_basecolor.jpg");
    create<Crystals>();

    modelRegistry.registerModel("boat", "assets/mdl/rowboat.obj");
    textureRegistry.registerTexture("boat", "assets/tex/rowboat.jpg");
    create<Rowboat>();

    modelRegistry.registerModel("cave", "assets/mdl/cave.obj");
    textureRegistry.registerTexture("cave", "../models/tamos.png",GL_MIRRORED_REPEAT);
    create<Cave>();

    modelRegistry.registerModel("water", "assets/mdl/water.obj");
    create<Water>();

    modelRegistry.registerModel("egg", "assets/mdl/dragon-egg.obj");
    textureRegistry.registerTexture("egg", "assets/tex/dragon-egg_body_basecolor.jpg");


    modelRegistry.registerModel("orb", "assets/mdl/sphere.obj");


    modelRegistry.registerModel("teapot", "assets/mdl/utah_teapot_full.obj");
    

    modelRegistry.registerModel("turtle", "assets/mdl/sea_turtle.obj");
    textureRegistry.registerTexture("turtle", "assets/tex/turtle.jpg");
    

    modelRegistry.registerModel("clownfish", "assets/mdl/clownfish.obj");
    textureRegistry.registerTexture("clownfish", "assets/tex/clownfish.jpg");
    
    create<DragonEgg>();

    flag_started = true;
    _audioEngine->playEffect("music");
}

/*======== CAPTILE GAME: DESTRUCTOR =========================================*/
CaptileGame::~CaptileGame() {
    delete hud;
    hud = nullptr;
}
/*===========================================================================*/

/*======== CAPTILE GAME: RANDOMIZE TILES ====================================*/
void CaptileGame::randomize() {
    for (int8_t i = 0; i < 5; i++) {
        for (int8_t j = 0; j < 5; j++) {
            rollTile(&board[i][j]);
            std::string* out = &dynamic_cast<CaptileGameHUD*>(hud)->tiles[i][j].button.label;

            if (board[i][j] == BOMB)
                *out = "X";
            else if (board[i][j] < 0)
                *out = "";
            else
                *out = std::to_string(board[i][j]);
        }
    }
};
/*===========================================================================*/

/*======== CAPTILE GAME: ROLL TILE ==========================================*/
void CaptileGame::rollTile(int8_t* tile) {
    /*-------- ROLL TO ROLL -------------------------------------------------*/
    if (!randChance(REROLL_RATIO)) return;
    /*-----------------------------------------------------------------------*/

    /*-------- ROLL FOR BOMB ------------------------------------------------*/
    // Bombs aren't rolled directly.  Instead, there is a chance the bomb
    // appears, determined.  Firstly, we determine if there are enough bombs
    if (numBombs < MAX_BOMBS && randChance(BOMB_RATIO)) {
        *tile = BOMB;
        numBombs++;
    }
    /*-----------------------------------------------------------------------*/

    /*-------- ROLL FOR A NUMBER --------------------------------------------*/
    else {
        // Note if this tile was a bomb and decrement the numBombs
        if (*tile == BOMB) numBombs--;

        *tile = randInt((-1 * NUM_BLANKS), 9);
    }
    /*-----------------------------------------------------------------------*/
}
/*===========================================================================*/

/*======== CAPTILE GAME: HANDLE CLICK =======================================*/
void CaptileGame::handleClick(const EventClick& ev) {
    scoreTiles(ev.column, ev.row);
}
/*===========================================================================*/

/*======== CAPTILE GAME: SCORE TILES ========================================*/
void CaptileGame::scoreTiles(int x, int y) {
    if (isBlank(board[x][y])) {
        // This is a blank. Move on.
        return;
    }

    bool bombFound = false;

    // Holds captured tiles to get sent to the animation subroutine
    // let animateArray = [[board_buttons[x][y],0]];

    // How far the captured tile is away from the epicenter.  Used to calculate
    // and create a rippling effect.
    int dircount = 1;

    std::vector<int> vertical, horizontal;
    vertical.reserve(5);
    horizontal.reserve(5);

    horizontal.insert(horizontal.begin(), board[x][y]);
    vertical.insert(vertical.begin(), board[x][y]);

    // Check up
    for (int u = y - 1; u >= 0 && !isBlank(board[x][u]); u--) {
        vertical.insert(vertical.begin(), captureTile(&board[x][u]));
        dynamic_cast<CaptileGameHUD*>(hud)->tiles[x][u].button.label = "";
        // animateArray.push([board_buttons[x][u],dircount]);
        // dircount++;
    }

    // dircount = 1;

    // Check down
    for (int d = y + 1; d < 5 && !isBlank(board[x][d]); d++) {
        vertical.push_back(captureTile(&board[x][d]));
        dynamic_cast<CaptileGameHUD*>(hud)->tiles[x][d].button.label = "";
        // animateArray.push([ board_buttons[x][d], dircount ]);
        // dircount++;
    }

    // dircount = 1;

    // Check left
    for (int l = x - 1; l >= 0 && !isBlank(board[l][y]); l--) {
        horizontal.insert(horizontal.begin(), captureTile(&board[l][y]));
        dynamic_cast<CaptileGameHUD*>(hud)->tiles[l][y].button.label = "";
        // animateArray.push([ board_buttons[l][y], dircount ]);
        // dircount++;
    }

    // dircount = 1;

    // Check right
    for (int r = x + 1; r < 5 && !isBlank(board[r][y]); r++) {
        horizontal.push_back(captureTile(&board[r][y]));
        dynamic_cast<CaptileGameHUD*>(hud)->tiles[r][y].button.label = "";
        // animateArray.push([ board_buttons[r][y], dircount ]);
        // dircount++;
    }

    int totalx = 0;
    int totaly = 0;

    // Tally up the scores.  If there's a bomb, immediately stop.
    for (int v = 0; v < vertical.size(); v++) {
        if (vertical[v] == 10) {
            bombFound = true;
            break;
        }
        totalx += vertical[v] * pow(10, v);
    }
    for (int h = 0; h < horizontal.size() && !bombFound; h++) {
        if (horizontal[h] == 10) {
            bombFound = true;
            break;
        }
        totaly += horizontal[h] * pow(10, h);
    }

    /*-------- HANDLE BOMBS -------------------------------------------------*/
    if (bombFound) {
        // Incur the score penalty.
        int penalty = -1 * BOMB_SCORE_PENALTY;
        eventQueue.enqueue(CAPBOMB, std::make_shared<const EventBomb>(penalty, BOMB_TIME_PENALTY));
        // Incur the time penalty.
        timer -= BOMB_TIME_PENALTY;
        score += penalty;
        dynamic_cast<CaptileGameHUD*>(hud)->score.update(score, penalty, glfwGetTime());
    }
    /*-------- TALLY UP SCORES AS NORMAL ------------------------------------*/
    else {
        int scoreChange;
        // If we captured only on a row, column, or isolated number, only count
        // the epicenter digit once.
        if (vertical.size() == 1 || horizontal.size() == 1) {
            scoreChange = totalx + totaly - captureTile(&board[x][y]);
        } else {
            scoreChange = totalx + totaly;
        }
        score += scoreChange;
        dynamic_cast<CaptileGameHUD*>(hud)->score.update(score, scoreChange, glfwGetTime());

        eventQueue.enqueue(SCORE, std::make_shared<const EventScore>(scoreChange));
    }
    /*-----------------------------------------------------------------------*/

    captureTile(&board[x][y]);
    dynamic_cast<CaptileGameHUD*>(hud)->tiles[x][y].button.label = "";
    // Send the captured tiles to play their ripple effect.
    // animate_iterator(animateArray, bombFound);
}
/*===========================================================================*/

/*======== CAPTILE GAME: DRAW HUD ===========================================*/
void CaptileGame::drawHud(double time) {
    GameHUDArgs args = GameHUDArgs(timer);
    hud->draw(time, args);
}
/*===========================================================================*/

/*======== CAPTILE GAME: MY LOGIC ===========================================*/
void CaptileGame::myLogic(double time, double delta) {
    if(!flag_started) return;
    refreshTimer -= delta;
    timer -= delta;
    if (refreshTimer <= 0) {
        randomize();
        refreshTimer = REFRESH_DELAY;
    }
}
/*===========================================================================*/
