#ifndef BOWLING_FRAME_H
#define BOWLING_FRAME_H

class Bowling_Frame {
public:
    Bowling_Frame(int );
    Bowling_Frame(int, int, int, int, Bowling_Frame*, Bowling_Frame*);
    ~Bowling_Frame();

    Bowling_Frame* next_frame();
    void next_frame(Bowling_Frame*);

    Bowling_Frame* prev_frame();
    void prev_frame(Bowling_Frame*);

    int score1();
    void score1(int);

    int score2();
    void score2(int);

    bool strike();
    void strike(bool);

    bool spare();
    void spare(bool);

    int frame_num();
    int frame_score();
    void update_scores();
	int score3();
    void score3(int score);

private:
    int score1_;
    int score2_;
    int score3_;   
    bool strike_;
    bool spare_;
    int frame_num_;
    int frame_score_;
    Bowling_Frame* next_frame_;
    Bowling_Frame* prev_frame_;
    bool roll_one_;
    bool roll_two_;
};

#endif