#include "utils.h"
#include <windows.h>

// 生成随机数
int RandomGapY()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());

    static std::uniform_int_distribution<> dist(100, 300);

    return dist(gen);
}
// 碰撞检测
bool CheckCollision(
    const Rect& a,
    const Rect& b)
{
    return
        a.x_ < b.x_ + b.w_ &&
        a.x_ + a.w_ > b.x_ &&
        a.y_ < b.y_ + b.h_ &&
        a.y_ + a.h_ > b.y_;
}

// 带Alpha通道的PNG贴图混合（支持半透明/全透明/不透明）
// dstX/dstY: 屏幕目标位置（左上角）
// img: 已加载的 IMAGE*（要求PNG带Alpha，loadimage 时须保留通道）
void DrawAlpha(int dstX, int dstY, IMAGE* img)
{
    if (!img) return;

    int sw = img->getwidth();
    int sh = img->getheight();

    DWORD* dst = GetImageBuffer();        // 屏幕缓冲区
    DWORD* src = GetImageBuffer(img);     // 源图缓冲区

    int dw = getwidth();
    int dh = getheight();

    // ---------- 1. 裁剪边界（防止越界） ----------
    int x0 = (dstX < 0) ? 0 : dstX;
    int y0 = (dstY < 0) ? 0 : dstY;
    int x1 = (dstX + sw > dw) ? dw : (dstX + sw);
    int y1 = (dstY + sh > dh) ? dh : (dstY + sh);

    // ---------- 2. 逐像素 Alpha Blending ----------
    for (int y = y0; y < y1; ++y)
    {
        int sy = y - dstY;          // 源图内行偏移
        int dstRow = y * dw;        // 屏幕行首索引
        int srcRow = sy * sw;       // 源图行首索引

        for (int x = x0; x < x1; ++x)
        {
            int sx = x - dstX;
            DWORD s = src[srcRow + sx];     // 源像素：0xAARRGGBB

            unsigned char a = (s >> 24) & 0xFF;
            if (a == 0) continue;           // 全透明：跳过

            int idx = dstRow + x;

            if (a == 255) {
                // 完全不透明：直接覆盖RGB，必须把Alpha位抹成0
                dst[idx] = s & 0x00FFFFFF;
                continue;
            }

            DWORD d = dst[idx];             // 背景像素

            // 提取源图 RGB
            unsigned char sr = (s >> 16) & 0xFF;
            unsigned char sg = (s >> 8) & 0xFF;
            unsigned char sb = s & 0xFF;

            // 提取背景 RGB
            unsigned char dr = (d >> 16) & 0xFF;
            unsigned char dg = (d >> 8) & 0xFF;
            unsigned char db = d & 0xFF;

            // Alpha 混合公式
            unsigned char r = (sr * a + dr * (255 - a)) / 255;
            unsigned char g = (sg * a + dg * (255 - a)) / 255;
            unsigned char b = (sb * a + db * (255 - a)) / 255;

            // 关键：用位运算组装 0x00RRGGBB，绝不能用 RGB() 宏！
            dst[idx] = (r << 16) | (g << 8) | b;
        }
    }
}