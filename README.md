# simon-says
Small simon says game programmed in C++ with the arduino library, and built with an arduino UNO.



Players can test their memory as the sequence they have to keep track of increases in length and speed. If they win, they get a cheerful winning tone. If they lose they get a game over buzzer along with their score in the console. 

## Parts list:
- 1 Arduino UNO or similar microcontroller
- 1 Breadboard
- 4 LEDs (Red, Green, Blue, Yellow)
- 4 220 Ohm resistors
- 1 Passive Piezo buzzer
- 1 Matrix Keypad
- 14 Jumper Wires



The game has 5 states: START, PLAY, WAIT, WIN, LOSE.
- START: Plays the start sequence and moves on to the next states.
- PLAY: Adds a new random step and plays the stored sequence, then moves on.
- WAIT: Handles player input and moves onto one of the next states (PLAY, WIN, or LOSE) depending on the input, if the input is correct and there is more of the sequence it goes back to PLAY, if the input is correct and the last step of the sequence has been reached it goes to WIN, if the input does not match the correct step in the sequence it moves to the LOSE state.
- WIN: Plays winning tone until a button is held, where it then restarts by clearing all variables and going back to the START state.
- LOSE: Plays the losing buzzer, resets game variables such as score, and then goes back to the START state.

## Challenges:
- At first the game would automatically lose at second correct press. This is because I was comparing a single press against the entire sequence which matched the first step, but did not match the following steps in the sequence which counted as a loss. I had to make a new variable step that tracked the player's position in relation to the sequence and compared the step with the current length of the sequence.

## What I learned: 
- How to better work with arrays, for example storing pins in arrays to work with them more easily.
- I got more practice with state machines and splitting the game into stages.
- Using a step variable to track the player's inputs against the sequence.
- Using serial monitor to debug

## Next Steps:
- Adding a display for different messages
- Switch keypad for pushbuttons for easier input handling.
- Practice PCB design by moving the design to its own PCB.

