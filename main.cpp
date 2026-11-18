#include <iostream>
#include "bowling_frame.h"
#include <random>
#include <vector> // vectors are easier to use than arrays, no clean-up required

using namespace std;

std::random_device dev_main;
std::mt19937 rng_main(dev_main());

int current_game_total(Bowling_Frame *first_frame)
{
	Bowling_Frame *temp = first_frame;
	int game_total = 0;
	int temp_total = 0;
	while (temp)
	{
		game_total += temp->frame_score(); // calculates game total by adding each frame
		temp = temp->next_frame();
	}

	return game_total;
}

int main() // our new main method, with the bowl frames (old one below)
{
	/************* START OF CHANGES - main ************/
	int frames_in_a_game = 10;

	// get player count
	int players;
	std::cout << "Player Count Is: ";
	std::cin >> players;
	std::cout << "\n";

	// make frames: 10 frames for each player
	std::vector<std::vector<Bowling_Frame *>> f_array(frames_in_a_game, std::vector<Bowling_Frame *>(players)); // creates 10 arrays of std:vector players

	for (int i = 0; i < frames_in_a_game; i++)
	{
		for (int j = 0; j < players; j++)
		{
			f_array[i][j] = new Bowling_Frame(i + 1);
		}
	}

	// link frames together
	for (int i = 0; i < frames_in_a_game; i++)
	{
		for (int j = 0; j < players; j++)
		{
			if (i < frames_in_a_game - 1)
				f_array[i][j]->next_frame(f_array[i + 1][j]);
			if (i > 0)
				f_array[i][j]->prev_frame(f_array[i - 1][j]);
		}
	}

	// set frame scores (i believe they use random values in bowling_frame.h. pretty cool huh.)

	for (int i = 0; i < (frames_in_a_game * 2 + 1); i++)
	{
		for (int j = 0; j < players; j++)
		{
			f_array[0][j]->update_scores();
		}
	}
	// print values

	// iterate through linked list and print values
	for (int j = 0; j < players; j++)
	{
		std::cout << "PLAYER " << j + 1 << "'s LEGENDARY STATS: \n"
							<< endl;
		Bowling_Frame *traverse = f_array[0][j];

		while (traverse)
		{
			std::cout << "Frame " << traverse->frame_num() << ": " << "  | "
								<< "Score 1: " << traverse->score1() << " | "
								<< "Score 2: " << traverse->score2() << ""
								<< endl;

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

	std::cout << "\n\nWINNER: PLAYER " << winner_number << " WITH LEGENDARY STATS: " << best_player_total << "\n"
						<< endl;

	// delete frames: clean-up. this should be the last step bicep tricep

	for (int i = 0; i < frames_in_a_game; i++)
	{
		for (int j = 0; j < players; j++)
		{
			delete f_array[i][j];
		}
	}

	// we can now call ourselves the.. academic weapons society.

	/************* END OF AUDITS ***************/
}

/*
int og_main() // was good while it lasted. A force to be reckoned with.
{
	// make frames:
	Bowling_Frame *f1 = new Bowling_Frame(1);
	Bowling_Frame *f2 = new Bowling_Frame(2);
	Bowling_Frame *f3 = new Bowling_Frame(3);

	// link frames together
	f1->next_frame(f2);

	f2->next_frame(f3);
	f2->prev_frame(f1);

	f3->prev_frame(f2);

	// set frame scores
	f1->update_scores();
	f1->update_scores();
	cout << "Frame 1 Total: " << current_game_total(f1) << endl;

	f1->update_scores();
	f1->update_scores();
	cout << "Frame 1 and 2 Total: " << current_game_total(f1) << endl;

	f1->update_scores();
	f1->update_scores();
	cout << "Frame 1,2,and 3 Total: " << current_game_total(f1) << endl;

	// print values
	cout << "Frame " << f1->frame_num() << ": " << endl
			 << " Score 1: " << f1->score1() << endl
			 << " Score 2: " << f1->score2() << endl;

	cout << "Frame " << f2->frame_num() << ": " << endl
			 << " Score 1: " << f2->score1() << endl
			 << " Score 2: " << f2->score2() << endl;

	cout << "Frame " << f3->frame_num() << ": " << endl
			 << " Score 1: " << f3->score1() << endl
			 << " Score 2: " << f3->score2() << endl;

	// iterate through linked list and print values
	Bowling_Frame *traverse = f1;

	while (traverse)
	{
		cout << "Frame " << traverse->frame_num() << ": " << endl
				 << " Score 1: " << traverse->score1() << endl
				 << " Score 2: " << traverse->score2() << endl;

		traverse = traverse->next_frame();
	}


}
*/
