#include "ScoreManager.h"
#include <fstream>
#include <algorithm>

// ÔØÈë
void ScoreManager::load()
{
    std::ifstream fin("bestscore.txt");

    if (!fin)
    {
        bestScore_ = 0;
        return;
    }

    if (!(fin >> bestScore_))
    {
        bestScore_ = 0;
    }
}

void ScoreManager::save() 
{
    std::ofstream fout("bestscore.txt");
    fout << bestScore_;
}

void ScoreManager::updateBestScore(int score) 
{
    bestScore_ = std::max(bestScore_, score);
}

int ScoreManager::getBestScore() const
{
    return bestScore_;
}