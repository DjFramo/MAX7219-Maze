// 26.06.2026
// Made by Dédjorn Frampton

// Include MAX7219 library
#include "LedControl.h"
#include <Vector.h>

/* Config for the MAX7219
 pin 12 is connected to the DataIn 
 pin 11 is connected to LOAD(CS)
 pin 10 is connected to the CLK 
 */
LedControl lc=LedControl(12,10,11,1);

// Config for the joystick
const int SW_pin = 2; // digital pin connected to switch output
const int X_pin = 0;  // analog pin connected to X output
const int Y_pin = 1;  // analog pin connected to Y output


void setup() {
  /*
   The MAX72XX is in power-saving mode on startup,
   we have to do a wakeup call
  */
  lc.shutdown(0,false);
  /* Set the brightness (0-15)) */
  lc.setIntensity(0,8);
  /* and clear the display */
  lc.clearDisplay(0);

// Setup for joystick (active-low switch. LOW when pressed)
  pinMode(SW_pin, INPUT);
  digitalWrite(SW_pin, HIGH);

// Serial setup
  Serial.begin(9600);
}



const byte congrats[] =
{ B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, 
  B00111110, B00100010, B00100010, B00000000, B00111110, B00100010, B00111110, B00000000,
  B00111110, B00100000, B00111110, B00000000, B00111001, B00101001, B00111111, B00000000,
  B00111110, B00010000, B00100000, B00010000, B00000000, B00111110, B00100010, B00111110,
  B00000010, B00000000, B00010000, B01111110, B00010010, B00000000, B00111010, B00101010,
  B00101110
};


template <size_t length>
void writeMessageOnMatrix(const byte (&message)[length]) {

  for (int i = 0; i < length - 7; i++) {
    lc.setColumn(0,0,message[i]);
    lc.setColumn(0,1,message[i+1]);
    lc.setColumn(0,2,message[i+2]);
    lc.setColumn(0,3,message[i+3]);
    lc.setColumn(0,4,message[i+4]);
    lc.setColumn(0,5,message[i+5]);
    lc.setColumn(0,6,message[i+6]);
    lc.setColumn(0,7,message[i+7]);
    delay(150);
  }
}


void dance() {

  const byte dance[] = {B00000000, B00001000, B01101011, B10011100};

  for (int i = 0; i < 5; i++) {
    lc.setColumn(0,0,dance[0]);
    lc.setColumn(0,1,dance[1]);
    lc.setColumn(0,2,dance[2]);
    lc.setColumn(0,3,dance[3]);
    lc.setColumn(0,4,dance[3]);
    lc.setColumn(0,5,dance[2]);
    lc.setColumn(0,6,dance[1]);
    lc.setColumn(0,7,dance[0]);
    delay(250);

    lc.setColumn(0,0,dance[1]);
    lc.setColumn(0,1,dance[2]);
    lc.setColumn(0,2,dance[3]);
    lc.setColumn(0,3,dance[3]);
    lc.setColumn(0,4,dance[2]);
    lc.setColumn(0,5,dance[1]);
    lc.setColumn(0,6,dance[0]);
    lc.setColumn(0,7,dance[0]);
    delay(250);

    lc.setColumn(0,0,dance[0]);
    lc.setColumn(0,1,dance[1]);
    lc.setColumn(0,2,dance[2]);
    lc.setColumn(0,3,dance[3]);
    lc.setColumn(0,4,dance[3]);
    lc.setColumn(0,5,dance[2]);
    lc.setColumn(0,6,dance[1]);
    lc.setColumn(0,7,dance[0]);
    delay(250);

    lc.setColumn(0,0,dance[0]);
    lc.setColumn(0,1,dance[0]);
    lc.setColumn(0,2,dance[1]);
    lc.setColumn(0,3,dance[2]);
    lc.setColumn(0,4,dance[3]);
    lc.setColumn(0,5,dance[3]);
    lc.setColumn(0,6,dance[2]);
    lc.setColumn(0,7,dance[1]);
    delay(250);

    lc.setColumn(0,0,dance[0]);
    lc.setColumn(0,1,dance[1]);
    lc.setColumn(0,2,dance[2]);
    lc.setColumn(0,3,dance[3]);
    lc.setColumn(0,4,dance[3]);
    lc.setColumn(0,5,dance[2]);
    lc.setColumn(0,6,dance[1]);
    lc.setColumn(0,7,dance[0]);
    delay(350);
  }
}





// Initializes the 17 x 17 matrix to create the maze
bool matrix16[16][16] = {
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
  {0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0},
  {0,0,1,0,1,1,1,0,1,0,1,1,1,1,1,0},
  {1,0,1,0,1,0,0,0,1,0,1,0,0,0,1,0},
  {1,0,1,0,1,0,1,0,1,0,1,1,1,0,1,0},
  {1,0,0,0,1,0,1,0,1,0,0,0,0,0,1,0},
  {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0},
  {1,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0},
  {1,0,1,1,1,1,1,1,1,0,1,1,1,0,1,0},
  {1,0,0,0,0,0,1,0,1,0,1,0,0,0,1,0},
  {1,0,1,1,1,0,1,0,1,0,1,0,1,1,1,0},
  {1,0,1,0,1,0,1,0,0,0,1,0,0,0,1,1},
  {1,0,1,0,1,0,1,1,1,1,1,1,1,0,0,0},
  {1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

bool matrix32[32][32] = {
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
  {0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0},
  {0,0,1,0,1,1,1,0,1,1,1,0,1,0,1,0,1,0,1,1,1,1,1,0,1,1,1,0,1,0,1,0},
  {1,0,1,0,0,0,1,0,1,0,0,0,1,0,1,0,0,0,1,0,0,0,1,0,1,0,0,0,1,0,1,0},
  {1,0,1,1,1,0,1,0,1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,0,1,0,1,1,1,0,1,0},
  {1,0,1,0,1,0,1,0,1,0,1,0,1,0,0,0,1,0,1,0,1,0,0,0,1,0,1,0,0,0,1,0},
  {1,0,1,0,1,0,1,0,1,0,1,0,1,1,1,0,1,0,1,1,1,1,1,1,1,0,1,0,1,1,1,0},
  {1,0,0,0,1,0,0,0,1,0,1,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0},
  {1,1,1,0,1,1,1,1,1,0,1,0,1,0,1,0,1,1,1,0,1,1,1,1,1,1,1,1,1,0,1,0},
  {1,0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,1,0},
  {1,0,1,1,1,0,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,0,1,0,1,1,1,1,1,1,1,0},
  {1,0,1,0,1,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,1,0,1,0},
  {1,0,1,0,1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,0},
  {1,0,1,0,1,0,0,0,1,0,0,0,1,0,1,0,1,0,0,0,1,0,0,0,1,0,1,0,1,0,1,0},
  {1,0,1,0,1,1,1,0,1,1,1,1,1,0,1,0,1,1,1,0,1,0,1,0,1,0,1,0,1,0,1,0},
  {1,0,1,0,1,0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,1,0,1,0},
  {1,0,1,0,1,0,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,0,1,0,1,0},
  {1,0,1,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,1,0,1,0,1,0},
  {1,0,1,0,1,1,1,1,1,1,1,1,1,0,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,0,1,0},
  {1,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,0,1,0,0,0,0,0,1,0,1,0},
  {1,0,1,0,1,1,1,1,1,1,1,1,1,0,1,1,1,0,1,0,1,0,1,1,1,1,1,1,1,0,1,0},
  {1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,1,0,0,0,1,0},
  {1,0,1,1,1,0,1,0,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,0,1,1,1,0},
  {1,0,1,0,0,0,1,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1,0,1,0,0,0,1,0},
  {1,0,1,0,1,1,1,1,1,0,1,1,1,1,1,0,1,1,1,0,1,0,1,0,1,0,1,1,1,0,1,0},
  {1,0,1,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,1,0,1,0,0,0,0,0,1,0},
  {1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0},
  {1,0,0,0,1,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,1,1},
  {1,1,1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,0,0,0},
  {1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};



int player[2] = {2,0};



void resetPlayer() {
  player[0] = 2; player[1] = 0;
}


void win() {
  resetPlayer();

  // Clears the screen in style
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      lc.setLed(0, i, j, 0);
      delay(62);
    }
  }

  writeMessageOnMatrix(congrats);
  delay(1000);
  dance();
  delay(1000);
  lc.clearDisplay(0);
}


// Traverse the maze with limited visibility of surroundings while the screen follows the player
template <size_t N>
void darkMaze(const bool (&matrix)[N][N]) {

  int row = 0, col = 0;
  int x = 0, y = 0;
  int matrix_X = 0, matrix_Y = 0;
  int prev_X = matrix_X, prev_Y = matrix_Y;
  lc.setLed(0, player[0], player[1], 1);
  // Maze must be a square
  int matrixLength = N;
  const int count = 2;
  int track = count;
  bool blink = true;


  resetPlayer();

  while(1) {

    x = analogRead(X_pin);  // Determine joysick position
    y = analogRead(Y_pin);

    // Joystick movement controls the player's position
    if (x < 256) {        // LEFT      
      if (player[1] > 0) {
        if (matrix[player[0]][player[1] - 1] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[1]--;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit a LEFT wall");
        }
      }
      else {
        Serial.println("Left boundary reached");
      }
    }
    else if (x > 768) {   // RIGHT 
      if (player[1] < matrixLength) {
        if (matrix[player[0]][player[1] + 1] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[1]++;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);

        }
        else {
          Serial.println("You've hit a RIGHT wall");
        }
      }
      else {
        Serial.println("Right boundary reached");
      }
    }

    if (y < 256) {        // UP
      if (player[0] > 0) {
        if (matrix[player[0] - 1][player[1]] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[0]--;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit an UPPER wall");
        }
      }
      else {
        Serial.println("Upper boundary reached");
      }
    }
    else if (y > 768) {   // DOWN 
      if (player[0] < matrixLength) {
        if (matrix[player[0] + 1][player[1]] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[0]++;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit a LOWER wall");
        }
      }
      else {
        Serial.println("Lower boundary reached");
      }
    }

    // Provides the congratulations for winning
    if (player[1] == matrixLength - 1) {
      win();
      return;
    }


    // Resets the player to the starting position
    if (digitalRead(SW_pin) == 0) {
      resetPlayer();
    }


    // Displays the maze around the player and controls the camera's "following" effect
    if (player[0] < 2) {
      row = 0;
      matrix_X = 0;
    }
    else if (player[0] > matrixLength - 3) {
      row = matrixLength - 5;
      matrix_X = 3;
    }
    else {
      row = player[0] - 2;
      matrix_X = player[0] / (matrixLength /  4);
    }

    if (player[1] < 2) {
      col = 0;
      matrix_Y = 0;
    }
    else if (player[1] > matrixLength - 3) {
      col = matrixLength - 5;
      matrix_Y = 3;
    }
    else {
      col = player[1] - 2;
      matrix_Y = player[1] / (matrixLength /  4);
    }


    int tempRow = row, tempCol = col;


    if (track == 0) {
      blink = !blink;
      track = count;
    }
    else { track--; }


    // Clears the screen if the displayed section must shift on the matrix
    if (prev_X != matrix_X) {
      prev_X = matrix_X;
      lc.clearDisplay(0);
    }
    else if (prev_Y != matrix_Y) {
      prev_Y = matrix_Y;
      lc.clearDisplay(0);
    }

    
    // Displays maze onto the LED array
    for (int i = matrix_X; i < (matrix_X + 5); i++, tempRow++) {
      for (int j = matrix_Y; j < (matrix_Y + 5); j++, tempCol++) {
        if (tempRow == player[0] && tempCol == player[1]) {
          lc.setLed(0, i, j, blink);
        }
        else {
          lc.setLed(0, i, j, matrix[tempRow][tempCol]);
        }
      }
      tempCol = col;
    }
    delay(250);
  }
}



// Traverse the maze while the screen follows the player
template <size_t N>
void dynamicMaze(const bool (&matrix)[N][N]) {

  int row = 0, col = 0;
  int x = 0, y = 0;
  lc.setLed(0, player[0], player[1], 1);
  // Maze must be a square
  int matrixLength = N;
  const int count = 2;
  int track = count;
  bool blink = true;


  resetPlayer();

  while(1) {

    x = analogRead(X_pin);  // Determine joysick position
    y = analogRead(Y_pin);

    // Joystick movement controls the player's position
    if (x < 256) {        // LEFT      
      if (player[1] > 0) {
        if (matrix[player[0]][player[1] - 1] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[1]--;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Player Position - ");
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit a LEFT wall");
        }
      }
      else {
        Serial.println("Left boundary reached");
      }
    }
    else if (x > 768) {   // RIGHT 
      if (player[1] < matrixLength) {
        if (matrix[player[0]][player[1] + 1] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[1]++;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Player Position - ");
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit a RIGHT wall");
        }
      }
      else {
        Serial.println("Right boundary reached");
      }
    }

    if (y < 256) {        // UP
      if (player[0] > 0) {
        if (matrix[player[0] - 1][player[1]] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[0]--;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Player Position - ");
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit an UPPER wall");
        }
      }
      else {
        Serial.println("Upper boundary reached");
      }
    }
    else if (y > 768) {   // DOWN 
      if (player[0] < matrixLength) {
        if (matrix[player[0] + 1][player[1]] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[0]++;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Player Position - ");
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit a LOWER wall");
        }
      }
      else {
        Serial.println("Lower boundary reached");
      }
    }

    // Provides the congratulations for winning
    if (player[1] == matrixLength - 1) {
      win();
      return;
    }


    // Resets the player to the starting position
    if (digitalRead(SW_pin) == 0) {
      resetPlayer();
    }


    // Displays the maze around the player and controls the camera's "following" effect
    if (player[0] < 3) {
      row = 0;
    }
    else if (player[0] > matrixLength - 5) {
      row = matrixLength - 8;
    }
    else {
      row = player[0] - 3;
    }

    if (player[1] < 3) {
      col = 0;
    }
    else if (player[1] > matrixLength - 5) {
      col = matrixLength - 8;
    }
    else {
      col = player[1] - 3;
    }

    int tempRow = row, tempCol = col;

    if (track == 0) {
      blink = !blink;
      track = count;
    }
    else { track--;}

    // Displays maze onto the LED array
    for (int i = 0; i < 8; i++, tempRow++) {
      for (int j = 0; j < 8; j++, tempCol++) {
        if (tempRow == player[0] && tempCol == player[1]) {
          lc.setLed(0, i, j, blink);
        }
        else {
          lc.setLed(0, i, j, matrix[tempRow][tempCol]);
        }
      }
      tempCol = col;
    }
    delay(250);
  }
}



// Traverse a maze where the screen is fixed on specific areas of the maze
template <size_t N>
void staticMaze(const bool (&matrix)[N][N]) {

  int row = 0, col = 0;
  int x = 0, y = 0;
  lc.setLed(0, player[0], player[1], 1);
  // Maze must be a square
  int matrixLength = N;
  const int count = 2;
  int track = count;
  bool blink = true;

  resetPlayer();

  while(1) {

    x = analogRead(X_pin);  // Determine joysick position
    y = analogRead(Y_pin);

    // Joystick movement controls the player's position
    if (x < 256) {        // LEFT      
      if (player[1] > 0) {
        if (matrix[player[0]][player[1] - 1] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[1]--;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Player Position - ");
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit a LEFT wall");
        }
      }
      else {
        Serial.println("Left boundary reached");
      }
    }
    else if (x > 768) {   // RIGHT 
      if (player[1] < matrixLength) {
        if (matrix[player[0]][player[1] + 1] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[1]++;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Player Position - ");
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit a RIGHT wall");
        }
      }
      else {
        Serial.println("Right boundary reached");
      }
    }

    if (y < 256) {        // UP
      if (player[0] > 0) {
        if (matrix[player[0] - 1][player[1]] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[0]--;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Player Position - ");
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit an UPPER wall");
        }
      }
      else {
        Serial.println("Upper boundary reached");
      }
    }
    else if (y > 768) {   // DOWN 
      if (player[0] < matrixLength) {
        if (matrix[player[0] + 1][player[1]] == 0) {
          lc.setLed(0, player[0], player[1], 0);
          player[0]++;
          lc.setLed(0, player[0], player[1], 1);
          track = count;
          blink = true;
          Serial.print("Player Position - ");
          Serial.print("Row: ");
          Serial.print(player[0]);
          Serial.print(" Col: ");
          Serial.println(player[1]);
        }
        else {
          Serial.println("You've hit a LOWER wall");
        }
      }
      else {
        Serial.println("Lower boundary reached");
      }
    }

    // Provides the congratulations for winning
    if (player[1] == matrixLength - 1) {
      win();
      return;
    }


    // Resets the player to the starting position
    if (digitalRead(SW_pin) == 0) {
      resetPlayer();
    }


    // Controls which section of the maze is displayed
    if (player[0] < 8) {
      row = 0;
    }
    else {
      row = 8;
    }

    if (player[1] < 8) {
      col = 0;
    }
    else {
      col = 8;
    }

    int tempRow = row, tempCol = col;

    if (track == 0) {
      blink = !blink;
      track = count;
    }
    else { track--;}

    // Displays maze onto the LED array
    for (int i = 0; i < 8; i++, tempRow++) {
      for (int j = 0; j < 8; j++, tempCol++) {
        if (tempRow == player[0] && tempCol == player[1]) {
          lc.setLed(0, i, j, blink);
        }
        else {
          lc.setLed(0, i, j, matrix[tempRow][tempCol]);
        }
      }
      tempCol = col;
    }
    delay(250);
  }
}




void loop() {
  dynamicMaze(matrix16);
}
