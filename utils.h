#pragma once
#include <random>
#include <graphics.h>


// 矩形
struct Rect {
    int x_;
    int y_; 
    int w_; 
    int h_;
};


int RandomGapY(); // 生成随机数
bool CheckCollision(const Rect& a, const Rect& b); // 碰撞检测

void DrawAlpha(int dstX, int dstY, IMAGE* img); // Alpha通道

