# 👋 HomeWork 4

Practice with linked-lists. Updating a bowling app.

# 🤓 Assignment overview and learning outcomes

In this assignment, we are going to apply what we have been learning. We will be updating an existing bowling application. 🚀

# 📝 Instructions

You can find the full instructions in hw4.pdf. Remember that your program **MUST** output something on the jenkins server console in order to receive **ANY** credit at all. See the instructions for more details on what your program should do and for a look at an example output. You must name your jenkins job **groupX-hw4**. For example, if I were in group10, my job would be named **group10-hw4**.

# 📝 Examples

I have included an example of how you can use a random number generator in the file titled testrand.cpp.

# Instructions Extended - What To Do:

For this assignment we will be adding to / modifying an existing application.
In the Bowling_Frame class modify update_scores method so that it now takes into account whether or not a strike or spare occured in a frame.
If so, it should correctly update the total score of the frame to reflect bonus points.
Also, if it is the last frame – there are 10 frames in a bowling game - (or second to last frame) correctly allows 1 - 2 more "rolls" in order to
correctly calculate the bonus for that frame.

In the main method, you need to:

- modify it so that it will accept 1 command-line argument that represents the number of players.
- It should print out an informative message if you try to call it without passing an argument for the number of players.
- Create an array of Bowling_Frame pointers. Array should have 1 element for each player.
- For example, a 3-player game would have a 1x3 array of Bowling_Frame pointers.
- use a loop to create 10 frames for each player, storing the first frame in your array
- example: 3 player array: 1st frame for player 1 is at array[0] 1st frame for player 2 is at array[1] etc...
- Be sure to set links for all frames that belong together so that you don't lose the frames.
- use "new" to create frames on heap
- use the new update_scores to set some scores on each frame
- print total game values using your helper function for every

\*/
