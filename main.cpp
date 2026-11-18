#include <iostream>
#include "bowling_frame.h"
#include <random>
#include <vector>
#include <cstdlib>

using namespace std;

std::random_device dev_main;
std::mt19937 rng_main(dev_main());

int current_game_total(Bowling_Frame *first_frame)
{
    Bowling_Frame *temp = first_frame;
    int game_total = 0;
    while (temp)
    {
        game_total += temp->frame_score();
        temp = temp->next_frame();
    }
    return game_total;
}

int main(int argc, char* argv[])
{
    const int frames_in_a_game = 10;

    if (argc < 2) {
        cerr << "Usage: ./a.out <number_of_players>" << endl;
        return 1;
    }

    int players = atoi(argv[1]);
    if (players < 1) {
        cerr << "Player count must be at least 1." << endl;
        return 1;
    }

    vector<vector<Bowling_Frame*>> f_array(
        frames_in_a_game, vector<Bowling_Frame*>(players));

    // make frames
    for (int i = 0; i < frames_in_a_game; i++)
        for (int j = 0; j < players; j++)
            f_array[i][j] = new Bowling_Frame(i + 1);

    // link frames (per player)
    for (int j = 0; j < players; j++)
        for (int i = 0; i < frames_in_a_game - 1; i++) {
            f_array[i][j]->next_frame(f_array[i + 1][j]);
            f_array[i + 1][j]->prev_frame(f_array[i][j]);
        }

    for (int j = 0; j < players; j++)
        f_array[0][j]->update_scores();

    for (int j = 0; j < players; j++) {
        cout << "Player " << j + 1 << "\n";
        for (int i = 0; i < frames_in_a_game; i++) {
            cout << "  Frame " << i + 1 << "\n"
                 << "    Score 1: " << f_array[i][j]->score1() << "\n"
                 << "    Score 2: " << f_array[i][j]->score2() << "\n";
            if (i == frames_in_a_game - 1 && f_array[i][j]->score3() != 0)
                cout << "    Score 3: " << f_array[i][j]->score3() << "\n";
        }
        cout << "Player " << j + 1 << " score is "
             << current_game_total(f_array[0][j]) << "\n";
    }

    for (int i = 0; i < frames_in_a_game; i++)
        for (int j = 0; j < players; j++)
            delete f_array[i][j];

    return 0;
}   