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

Bowling_Frame::Bowling_Frame(int s1, int s2, int fnum, int fs, Bowling_Frame *prev, Bowling_Frame *next)
{
    score1_ = s1;
    score2_ = s2;
    score3_ = 0;
    strike_ = false;
    spare_ = false;
    frame_num_ = fnum;
    frame_score_ = fs;
    next_frame_ = next;
    prev_frame_ = prev;
    roll_one_ = true;
    roll_two_ = true;
    roll_three_ = false;
}

Bowling_Frame::~Bowling_Frame()
{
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

int Bowling_Frame::frame_num() { return frame_num_; }
int Bowling_Frame::frame_score() { return frame_score_; }

int Bowling_Frame::score3() { return score3_; }
void Bowling_Frame::score3(int score) { score3_ = score; }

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
    }
    else if (!next_frame_ && (strike_ || spare_) && (score2_ == 10 || score1_ + score2_ == 10) && !roll_three_) // No Next Frame Means Last Roll 3
    {
        std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);
        score3_ = dist10(rng);
        roll_three_ = true;

        if (score3_ == 10)
            strike_ = true;
    }
    else if (!next_frame_ && (strike_ || spare_) && !roll_three_) // No Next Frame Means Last Roll 3 (if spare, keep pins)
    {
        std::uniform_int_distribution<std::mt19937::result_type> distX(0, 10 - score2_);
        score3_ = distX(rng);
        roll_three_ = true;

        if (score3_ == 10)
            spare_ = true;
    }

    /************* END OF AUDITS ***************/

    /************* START OF CHANGES - STRIKE OR SPARE ************/

    if (frame_num_ == 10)
    {
        frame_score_ = score1_ + score2_ + score3_;
    }
    else if (strike_)
    {
        int bonus = 0;
        if (next_frame_)
        {
            bonus += next_frame_->score1();
            if (next_frame_->strike()) // Get The Strike Bonus if the Very Next Frame Happens To Be Strike
            {
                if (next_frame_->next_frame())
                    bonus += next_frame_->next_frame()->score1();
            }
            else
            {
                bonus += next_frame_->score2();
            }
        }
        frame_score_ = 10 + bonus;
    }
    else if (spare_)
    {
        int bonus = next_frame_ ? next_frame_->score1() : 0;
        frame_score_ = 10 + bonus;
    }
    else
    {
        frame_score_ = score1_ + score2_;
    }
    /************* END OF AUDITS ***************/
}

/*
Other update

void Bowling_Frame::update_scores()
{
    if (!roll_one_)
    {
        std::uniform_int_distribution<int> dist10(0, 10);
        score1_ = dist10(rng);
        roll_one_ = true;
        if (score1_ == 10)
            strike_ = true;
    }
    if (roll_one_ && !strike_ && !roll_two_)
    {
        std::uniform_int_distribution<int> distX(0, 10 - score1_);
        score2_ = distX(rng);
        roll_two_ = true;
        if (score1_ + score2_ == 10)
            spare_ = true;
    }

    if (frame_num_ == 10)
    {
        if (strike_)
        {
            // Ball 2 (always)
            if (!roll_two_)
            {
                std::uniform_int_distribution<int> dist10(0, 10);
                score2_ = dist10(rng);
                roll_two_ = true;
            }
            // Ball 3 (if ball 1 or ball 2 was a strike)
            if (score1_ == 10 || score2_ == 10)
            {
                std::uniform_int_distribution<int> dist10b(0, 10);
                score3_ = dist10b(rng);
            }
        }
        else if (spare_)
        {
            // Ball 3 (one extra after spare)
            std::uniform_int_distribution<int> dist10(0, 10);
            score3_ = dist10(rng);
        }
    }

    if (next_frame_)
        next_frame_->update_scores();

    if (frame_num_ == 10)
    {
        frame_score_ = score1_ + score2_ + score3_;
    }
    else if (strike_)
    {
        int bonus = 0;
        if (next_frame_)
        {
            bonus += next_frame_->score1();
            if (next_frame_->strike())
            {
                if (next_frame_->next_frame())
                    bonus += next_frame_->next_frame()->score1();
            }
            else
            {
                bonus += next_frame_->score2();
            }
        }
        frame_score_ = 10 + bonus;
    }
    else if (spare_)
    {
        int bonus = next_frame_ ? next_frame_->score1() : 0;
        frame_score_ = 10 + bonus;
    }
    else
    {
        frame_score_ = score1_ + score2_;
    }
}
*/