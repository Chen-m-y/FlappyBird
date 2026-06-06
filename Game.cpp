#include "Game.h"

// 初始化窗口
Game::Game()
{
    initgraph_g();
    loadimage_g();

    initializeGameState();

    scoreManager_.load();
}

void Game::resetGame() 
{
    initializeGameState();
}

void Game::initgraph_g()
{
    initgraph(WIN_W, WIN_H);
}

void Game::loadimage_g()
{
    loadimage(&bg_, _T("assets/background.png"), WIN_W, WIN_H, true); // background
    loadimage(&birdImg_, _T("assets/bird.png"), kBirdWidth, kBirdHeight, true);
    loadimage(&pipeUpImg_, _T("assets/pipe_up.png"), kPipeWidth, kPipeHeight, true);
    loadimage(&pipeDownImg_, _T("assets/pipe_down.png"), kPipeWidth, kPipeHeight, true);
}

void Game::initializeGameState()
{
    bgOffset_ = 0;      // 背景偏移
    score_ = 0;
    state_ = GameState::Ready;

    bird_.x_ = 120;    bird_.y_ = 240;
    bird_.vy_ = 0.0f;  bird_.gravity_ = 0.2f;

    // pipes_.erase(pipes_.begin(), pipes_.begin() + kPipeCount-1)
    pipes_.clear();;
    for (int i = 0; i < kPipeCount; ++i) {
        pipes_.push_back({
            WIN_W + i * kPipeSpacing,
            RandomGapY(),
            false
            });
    }
    rightmostx_ = pipes_[0].x_;

    previousSpace_ = false;
    currentSpace_ = false;
    previousR_ = false;
    currentR_ = false;
}

bool Game::isSpaceDown() const {
    return !previousSpace_ && currentSpace_;
}
bool Game::isRDown() const {
    return !previousR_ && currentR_;
}

// 处理输入
void Game::processInput() 
{
    previousSpace_ = currentSpace_; // 注意：要保存的是上一帧的状态
    currentSpace_ = GetAsyncKeyState(VK_SPACE) & 0x8000; // 获取当前帧，这样就符合变量的实际意义
    previousR_ = currentR_;
    currentR_ = GetAsyncKeyState('R') & 0x8000;
    
    if (isSpaceDown()) {
        if (state_ == GameState::Ready) {
            state_ = GameState::Playing;
        }
        else if (state_ == GameState::Playing) {
            bird_.vy_ = -4.0f;
        }
    }
    if (state_ == GameState::GameOver) {
        if (isRDown()) {
            resetGame();
        }
    }
}

void Game::updatebird() {
    // bird_:
    if (bird_.y_ > WIN_H - kBirdHeight) {
        bird_.y_ = WIN_H - kBirdHeight;
        bird_.vy_ = 0.0f;
    }
    if (bird_.y_ < 0) {
        bird_.y_ = 0;
        bird_.vy_ = 0.0f;
    }
    bird_.vy_ += bird_.gravity_;
    bird_.y_ += bird_.vy_;
}
void Game::update() 
{
    if (state_ != GameState::Playing) {
        return;
    }
    updatebird();
    birdRect = {
        bird_.x_ + 10,
        bird_.y_ + 8,
        kBirdWidth - 20,
        kBirdHeight - 20
    };

    // bgOffset_
    bgOffset_ += BscrollSpeed;
    bgOffset_ %= WIN_W; // 取模防止无限大

    // pipes_的更新逻辑:
    for (Pipe& pipe : pipes_) {
        pipe.x_ -= kScrollSpeed;
        if (pipe.x_ < -kPipeWidth) {
            rightmostx_ = pipes_[0].x_; // 每次计算最大值前重新初始化
            for (const Pipe& otherpipe : pipes_) {
                if (otherpipe.x_ > rightmostx_) {
                    rightmostx_ = otherpipe.x_;
                }
            }
            pipe.x_ = rightmostx_ + kPipeSpacing;
            pipe.gapY_ = RandomGapY();
            pipe.passed_ = false;
        }
        upperPipe = {
            pipe.x_ + kPipeWidthPadding +10,
            pipe.gapY_ - kPipeHeight + kPipeTopPadding,
            kPipeWidth - 2*kPipeWidthPadding -20,
            kPipeHeight - kPipeTopPadding
        };
        lowerPipe = {
            pipe.x_ + kPipeWidthPadding,
            pipe.gapY_ + kPipeGap + kPipeBottomPadding,
            kPipeWidth - 2*kPipeWidthPadding,
            kPipeHeight 
        };
        if (pipe.x_ + kPipeWidth < bird_.x_ && !pipe.passed_) {
            ++score_;
            pipe.passed_ = true;
        }
        
        if (CheckCollision(birdRect, upperPipe) ||
            CheckCollision(birdRect, lowerPipe))
        {
            enterGameOver();
        }
    }

}
void Game::enterGameOver()
{
    state_ = GameState::GameOver;

    scoreManager_.updateBestScore(score_);
    scoreManager_.save();
}

void Game::render() 
{
    // 字体设置
    setbkmode(TRANSPARENT);
    settextstyle(40, 0, _T("Consolas"));

    putimage(-bgOffset_, 0, &bg_); // 绘制背景
    putimage(WIN_W - bgOffset_, 0, &bg_);
    DrawAlpha(bird_.x_, bird_.y_, &birdImg_); // 绘制小鸟
    // 绘制pipe
    setlinecolor(RED);
    for (const Pipe& pipe : pipes_) {
        DrawAlpha(pipe.x_, pipe.gapY_ - kPipeHeight, &pipeUpImg_);
        DrawAlpha(pipe.x_, pipe.gapY_ + kPipeGap, &pipeDownImg_);
        /* 碰撞框显示 */
        rectangle(
            upperPipe.x_,
            upperPipe.y_,
            upperPipe.x_ + upperPipe.w_,
            upperPipe.y_ + upperPipe.h_
        );
        rectangle(
            lowerPipe.x_,
            lowerPipe.y_,
            lowerPipe.x_ + lowerPipe.w_,
            lowerPipe.y_ + lowerPipe.h_
        );
    }
    // 绘制分数：
    _stprintf_s(buf, _countof(buf), _T("Score: %d"), score_);  // 第二个参数是buf的大小
    outtextxy(25, 15, buf);
    _stprintf_s(buf, _countof(buf), _T("BestScore: %d"), scoreManager_.getBestScore());
    outtextxy(25, 45, buf);
    // Draw Ready UI
    if (state_ == GameState::Ready)
    {
        outtextxy(100, 220, _T("Press SPACE to Restart"));
    }
    // Draw GameOver UI
    if (state_ == GameState::GameOver) // 有UI层级（渲染顺序）的问题
    {
        outtextxy(170, 180, _T("GAME OVER"));
        outtextxy(100, 220, _T("Press R to Restart"));
    }
    rectangle(
        birdRect.x_,
        birdRect.y_,
        birdRect.x_ + birdRect.w_,
        birdRect.y_ + birdRect.h_
    );
    
    FlushBatchDraw();
}

void Game::run()
{
    BeginBatchDraw(); // 开启内存缓冲绘制模式
    while (true)
    {
        processInput();
        update();
        render();

        Sleep(16);
    }

    EndBatchDraw();
    closegraph();
}

