#include <Keypad.h>

//Different game states
enum gameState {
  START,
  PLAY,
  WAIT,
  WIN,
  LOSE
};

//pins
const int ledPins[] = { 10, 11, 12, 13 };
const int buzzer = 5;


const byte ROWS = 2;
const byte COLS = 2;  //two rows and two columns

byte rowPins[ROWS] = { 9, 8 };
byte colPins[COLS] = { 7, 6 };

const char keys[ROWS][COLS] = {
  { '1', '2' },
  { '4', '5' }
};

//array to translate the values of the keys into a 1x4
const char keyVals[] = { '1', '2', '4', '5' };

//making the keypad object
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int notes[] = { 523, 659, 783, 1046 };


int arrayLength;
//for storing the game sequence and the player's position
const int MAX_ROUNDS = 50;
int sequence[MAX_ROUNDS];
int seqLen = 0;
int step = 0;

//gap between led lighting in sequence
int gap = 500;
int score = 0;
gameState state = START;

//resets the various game variables
void reset();
//function to flash an led
void flash(int index, int del, int dur);

void setup() {
  Serial.begin(9600);
  //size of the array storing the leds & buttons
  arrayLength = sizeof(ledPins) / sizeof(ledPins[0]);
  for (int i = 0; i < arrayLength; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  randomSeed(analogRead(0));
}

void loop() {
  char key = keypad.getKey();

//starting state
  if (state == START) {
    //starting sequence
    for (int i = 0; i < arrayLength; i++) {
      digitalWrite(ledPins[i], HIGH);
      tone(buzzer, notes[i], 120);
      delay(200);
    }

    delay(800);
    for (int i = 0; i < arrayLength; i++) {
      digitalWrite(ledPins[i], LOW);
    }
    state = PLAY;
  }
//playing sequence
  else if (state == PLAY) {

    //gap decreases as game progresses
    if (seqLen > 0 && seqLen % 3 == 0) { gap -= 15; }
    gap = max(gap, 200);

    //adds a random step between 0 & 3 to the sequence
    sequence[seqLen] = random(arrayLength);
    seqLen++;

    for (int i = 0; i < seqLen; i++) {
      flash(sequence[i], gap, gap);
    }

    state = WAIT;
  }

//handling input
  else if (state == WAIT) {

    if (key != NO_KEY) {
      //traverses the game sequence step by step until reaching end or until wrong input
      if (key == keyVals[sequence[step]]) {
        flash(sequence[step], 300, 500);
        step++;

        //if the player makes it as far as the length of the sequence a round is complete
        if (step == seqLen) {
          score++;
          step = 0;
          tone(buzzer, 1000, 500);

          //if the player reaches the end of the sequence go to winning state
          if (seqLen == MAX_ROUNDS) {
            Serial.println("YOU WIN!!!Hold Any Button To Restart");
            delay(500);
            state = WIN;
          } else {
            //if there is more to go, go to play state
            delay(1000);
            state = PLAY;
          }
        }
        //if key is wrong go to losing state 
      } else {
        state = LOSE;
      }
    }
  }
//winning state
  else if (state == WIN) {
    //if button is pressed resets game, otherwise plays winning sequence
    if (key != NO_KEY) {
      reset();
    } else {
      for (int i = 0; i < arrayLength; i++) {
        flash(i, 100, 120);
      }
    }
  }

//losing state
  else if (state == LOSE) {
    Serial.print("Score: ");
    Serial.println(score);
    digitalWrite(ledPins[0], HIGH);
    tone(buzzer, 100, 1000);
    delay(1000);
    reset();
  }
}



void reset() {
  score = 0;
  seqLen = 0;
  gap = 500;
  step = 0;
  state = START;
}

void flash(int index, int del, int dur) {
  digitalWrite(ledPins[index], HIGH);
  tone(buzzer, notes[index], dur);
  delay(del);
  digitalWrite(ledPins[index], LOW);
  delay(del);
}
