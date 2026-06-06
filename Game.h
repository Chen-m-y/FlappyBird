#pragma once
#include <graphics.h>
#include <Windows.h>
#include <vector>
#include "Constants.h"
#include "utils.h"
#include "ScoreManager.h"


enum class GameState
{
    Ready,
    Playing,
    Paused,
    GameOver
};

struct Bird {
    int x_;
    int y_;
    float vy_;
    float gravity_;
};
struct Pipe {
    int x_;
    int gapY_; // 空隙顶部的 y 坐标
    bool passed_; // 记录通过积分
};


class Game
{
public:
    Game();

    void processInput();
    void update();
    void updatebird();
    void render();
    void resetGame();
    void initializeGameState();
    void initgraph_g();
    void loadimage_g();

    void enterGameOver();

    void run();

private:
    Bird bird_;
    ScoreManager scoreManager_;

    std::vector<Pipe> pipes_;

    IMAGE bg_;
    IMAGE birdImg_;
    IMAGE pipeUpImg_;
    IMAGE pipeDownImg_;

    int score_;
    TCHAR buf[64];
    int bgOffset_;
    int rightmostx_;

    GameState state_;
    bool currentSpace_ = false;
    bool previousSpace_ = false;

    bool currentR_ = false;
    bool previousR_ = false;

    bool isSpaceDown() const;
    bool isRDown() const;

    Rect birdRect;
    Rect upperPipe;
    Rect lowerPipe;
};
