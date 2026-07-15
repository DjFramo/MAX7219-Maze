Introduction:

This program allows the user to traverse a maze (16x16 or 32x32) on the MAX7219 using an analog joystick for player control. The player's icon is represented by a blinking light at the start of the maze.

This folder contains the Excel file "maze Graphics.xlsm" and the Arduino files "maze.ino", along with the header file "LedControl.zip", necessary for the program to run correctly.



"maze Graphics.xlsm":

The Excel file "maze Graphics.xlsm" provides a space for manual creation of a 16x16 and 32x32 maze by highlighting cell. These highlighted cells result in the respective bits for the maze to be generated allowing the maze to be copied from the Excel sheet into the respective matrix array within the Arduino file "maze.ino".



"maze.ino":

This program runs the maze game. There are three game modes which can be played using either of the two maze sizes.
To alter the game mode, the appropriate function must be called in the "void loop()" function.

The game modes are:
	1) darkMaze()
	2) dynamicMaze()
	3) staticMaze()



Each game mode can be played using either maze size (16x16 or 32x32):
	1) darkMaze(matrix16)
	2) darkMaze(matrix32)



Setup:

The following libraries must be included into the Arduino IDE:
	1) LedControl.h
	2) Vector.h

For configuration of the MAX7219:
	digital pin 12 is connected to the DataIn 
	digital pin 11 is connected to LOAD(CS)
	digital pin 10 is connected to the CLK 

For configuration of the joystick:
	digital pin 2 is connected to switch output
	 analog pin 0 is connected to the X output
	 analog pin 1 is connected to the Y output



Enjoy :)











