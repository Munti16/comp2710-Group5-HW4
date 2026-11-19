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

int main(int argc, char *argv[])
{
	const int frames_in_a_game = 10;

	int players;
	std::cout << "Player count is: ";
	std::cin >> players;
	std::cout << endl;

	if (players < 1)
	{
		cerr << "Player count must be at least 1." << endl;
		return 1;
	}

	vector<vector<Bowling_Frame *>> f_array(
			frames_in_a_game, vector<Bowling_Frame *>(players));

	// make frames
	for (int i = 0; i < frames_in_a_game; i++)
		for (int j = 0; j < players; j++)
			f_array[i][j] = new Bowling_Frame(i + 1);

	// link frames (per player)
	for (int j = 0; j < players; j++)
		for (int i = 0; i < frames_in_a_game - 1; i++)
		{
			f_array[i][j]->next_frame(f_array[i + 1][j]);
			f_array[i + 1][j]->prev_frame(f_array[i][j]);
		}

	for (int i = 0; i < (frames_in_a_game * 2 + 1); i++)
	{
		for (int j = 0; j < players; j++)
		{
			f_array[0][j]->update_scores();
		}
	}

	// iterate through linked list and print values
	for (int j = 0; j < players; j++)
	{
		std::cout << "\nPLAYER " << j + 1 << "'s STATS: \n"
							<< endl;
		Bowling_Frame *traverse = f_array[0][j];

		while (traverse)
		{
			std::cout << "Frame " << traverse->frame_num() << ": " << "  | "
								<< "Score 1: " << traverse->score1() << " | "
								<< "Score 2: " << traverse->score2();

			if (traverse->frame_num() == frames_in_a_game)
				std::cout << " | Score 3: " << traverse->score3();

			std::cout << endl;

			traverse = traverse->next_frame();
		}
	}

	// calculate winner

	int winner_number = 1;
	int best_player_total = 0;

	for (int j = 0; j < players; j++)
	{
		Bowling_Frame *traverse = f_array[0][j];
		int curr_player_total = current_game_total(traverse);

		if (best_player_total < curr_player_total)
		{
			winner_number = j + 1;
			best_player_total = curr_player_total;
		}
	}

	std::cout << "\n\nWINNER: PLAYER " << winner_number << " WITH LEGENDARY TOTAL SCORE: " << best_player_total << "\n"
						<< endl;

	for (int i = 0; i < frames_in_a_game; i++)
		for (int j = 0; j < players; j++)
			delete f_array[i][j];

	return 0;
}