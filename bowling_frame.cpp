#include "bowling_frame.h"
#include <random>

std::random_device dev;
std::mt19937 rng(dev());

Bowling_Frame::Bowling_Frame(int fnum)
{
	score1_ = 0;
	score2_ = 0;
	score3_ = 0;
	strike_ = false;
	spare_ = false;
	frame_num_ = fnum;
	frame_score_ = 0;

	next_frame_ = NULL;
	prev_frame_ = NULL;

	roll_one_ = false;
	roll_two_ = false;
	roll_three_ = false;
}

Bowling_Frame::~Bowling_Frame()
{
	free(next_frame_);
	free(prev_frame_);
}

Bowling_Frame *Bowling_Frame::next_frame() { return next_frame_; }
void Bowling_Frame::next_frame(Bowling_Frame *new_frame) { next_frame_ = new_frame; }

Bowling_Frame *Bowling_Frame::prev_frame() { return prev_frame_; }
void Bowling_Frame::prev_frame(Bowling_Frame *new_frame) { prev_frame_ = new_frame; }

int Bowling_Frame::score1() { return score1_; }
void Bowling_Frame::score1(int score) { score1_ = score; }

int Bowling_Frame::score2() { return score2_; }
void Bowling_Frame::score2(int score) { score2_ = score; }

bool Bowling_Frame::strike() { return strike_; }
void Bowling_Frame::strike(bool value) { strike_ = value; }

bool Bowling_Frame::spare() { return spare_; }
void Bowling_Frame::spare(bool value) { spare_ = value; }

int Bowling_Frame::frame_num()
{
	return frame_num_;
}

int Bowling_Frame::frame_score()
{
	return frame_score_;
}

/** Change: It Will Only Do One Score Per Frame */
void Bowling_Frame::update_scores()
{
	std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);

	if (!roll_one_)
	{
		score1_ = dist10(rng);
		roll_one_ = true;

		if (score1_ == 10)
			strike_ = true;
	}
	else if (!strike_ && !roll_two_)
	{
		std::uniform_int_distribution<std::mt19937::result_type> distX(0, 10 - score1_);
		score2_ = distX(rng);
		roll_two_ = true;

		if ((score1_ + score2_) == 10)
			spare_ = true;
	}
	else if (next_frame_)
		next_frame_->update_scores();

	/************* START OF CHANGES - Roll 10 ************/

	else if (!next_frame_ && strike_ && !roll_two_) // No Next Frame Means 2nd roll resets if 1st roll is strike
	{
		std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);
		score2_ = dist10(rng);
		roll_two_ = true;

		if (score1_ == 10)
			strike_ = true;
	}
	else if (!next_frame_ && strike_ && !roll_three_) // No Next Frame Means Last Roll 3
	{
		std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);
		score3_ = dist10(rng);
		roll_three_ = true;

		if (score3_ == 10)
			strike_ = true;
	}
	else if (!next_frame_ && spare_ && !roll_three_) // No Next Frame Means Last Roll 3 (if spare, keep pins)
	{
		std::uniform_int_distribution<std::mt19937::result_type> distX(0, 10 - score2_);
		score3_ = distX(rng);
		roll_three_ = true;

		if (score3_ == 10)
			spare_ = true;
	}

	// I got this under control. Real Control? I don't know if reality agrees.

	/************* END OF AUDITS ***************/

	/************* START OF CHANGES - STRIKE OR SPARE ************/
	int score1_bonus = 0;
	int score2_bonus = 0;

	if (prev_frame_ && prev_frame_->strike())
	{
		score1_bonus = score1_;
		score2_bonus = score2_;
	}
	else if (prev_frame_ && prev_frame_->spare() && roll_one_)
	{
		score1_bonus = score1_;
	}

	/************* END OF AUDITS ***************/
	frame_score_ = score1_ + score2_ + score1_bonus + score2_bonus; // Here lies our faithful servant frame_score_, who survived the glitches and gutter balls I snuck into the file. :)
}
