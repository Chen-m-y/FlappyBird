#pragma once
class ScoreManager
{
public:
	void load();
	void save();
	void updateBestScore(int score);
	int getBestScore() const;


private:
	int bestScore_ = 0;
	
};