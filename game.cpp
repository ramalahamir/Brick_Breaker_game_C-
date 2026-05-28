//============================================================================
// Name        : .cpp
// Author      : Sibt ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Centipede...
//============================================================================

#ifndef CENTIPEDE_CPP_
#define CENTIPEDE_CPP_
#include "util.h"
#include <cmath> // for basic math functions such as cos, sin, sqrt
#include <iostream>
#include <string>

// MY HEADER FILES
#include "Level.h"

using namespace std;

// seed the random numbers generator by current time (see the documentation of
// srand for further help)...

/* Function sets canvas size (drawing area) in pixels...
 *  that is what dimensions (x and y) your game will have
 *  Note that the bottom-left coordinate has value (0,0) and top-right
 * coordinate has value (width-1,height-1)
 * */
void SetCanvasSize(int width, int height)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1,
            1); // set the screen size to given width and height.
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// USING ONLY ONE GLOBAL VARIABLE
Level startLevel(3);

/*
 * This function is called after every 1000.0/FPS milliseconds
 * (FPS is defined on in the beginning).
 * You can use this function to animate objects and control the
 * speed of different moving objects by varying the constant FPS.
 *
 * */
void Timer(int m)
{
    // once again we tell the library to call our Timer function after next
    // 1000/FPS
    glutTimerFunc(5000.0, Timer, 0);
}

void GameDisplay() /**/
{
    // set the background color using function glClearColor.
    // to change the background play with the red, green and blue values below.
    // Note that r, g and b values must be in the range [0,1] where 0 means dim
    // rid and 1 means pure red and so on.

    glClearColor(0 /*Red Component*/, 0, // 148.0/255/*Green Component*/,
                 0.0 /*Blue Component*/,
                 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
    glClear(GL_COLOR_BUFFER_BIT);        // Update the colors

    startLevel.board();
    // levels are only displayed when user wins
    if (!(startLevel.winsLevelOne || startLevel.gameOverLevelOne))
    {
        startLevel.levelOneDisplayPattern();
    }
    if (startLevel.gameOverLevelOne)
    { // if user loses no next level is displayed
        startLevel.userLosesBoard();
    }
    else if (!(startLevel.winsLevelTwo) && startLevel.winsLevelOne)
    {
        startLevel.levelTwoDisplayPattern();
    }
    if (startLevel.gameOverLevelTwo)
    {
        startLevel.userLosesBoard();
    }
    else if (!(startLevel.winsLevelThree) && startLevel.winsLevelTwo)
    {
        startLevel.levelThreeDisplayPattern();
    }
    if (startLevel.gameOverLevelThree)
    {
        startLevel.userLosesBoard();
    }
    else if (startLevel.winsLevelThree)
    {
        startLevel.USERWINS_Board();
    }

    startLevel.P1.Display();
    if (startLevel.level == 3)
        startLevel.upperPaddle.Display();

    for (int i = 0; i < 10; i++)
    {
        if (startLevel.Power[i] != nullptr)
        {
            if (startLevel.Power[i]->powerUp_TriggerActivater())
            {
                startLevel.Power[i]->stoppingBecauseCollided =
                    startLevel.Power[i]->collisionWithPaddle(
                        startLevel.P1.getter_x(), startLevel.P1.getter_y(),
                        startLevel.P1.length, startLevel.powerColor,
                        startLevel.GreenPowerUpActivate,
                        startLevel.BluePowerUpActivate,
                        startLevel.RedPowerUpActivate,
                        startLevel.PinkPowerUpActivate,
                        startLevel.YellowPowerUpActivate);
                startLevel.Power[i]->powerUpMovement();
            }
            // GREEN POWERUP
            if (startLevel.GreenPowerUpActivate)
            {
                startLevel.P1.length = 12;
                // startLevel.upperPaddle.length = 12;	  // segmentation fault?

                startLevel.GreenpowerUpTimer++;

                if (startLevel.GreenpowerUpTimer >= 2550)
                {
                    startLevel.GreenPowerUpActivate = false;
                    startLevel.P1.length = 6;
                    startLevel.upperPaddle.length = 6;
                    startLevel.GreenpowerUpTimer = 0;
                }
            }
            // PINK POWERUP
            else if (startLevel.PinkPowerUpActivate)
            {
                startLevel.P1.length = 3;
                startLevel.upperPaddle.length = 3;

                startLevel.PinkpowerUpTimer++;

                if (startLevel.PinkpowerUpTimer >= 2550)
                {
                    startLevel.PinkPowerUpActivate = false;
                    startLevel.P1.length = 6;
                    startLevel.upperPaddle.length = 6;
                    startLevel.PinkpowerUpTimer = 0;
                }
            }
            // BLUE POWERUP
            // if (startLevel.BluePowerUpActivate) {
            // 	startLevel.B1.setter_speed(1);
            // 	startLevel.BluepowerUpTimer++;

            // 	if (startLevel.BluepowerUpTimer >= 2500) {
            // 		startLevel.BluePowerUpActivate = false;
            // 		startLevel.B1.setter_speed(3);
            // 		startLevel.BluepowerUpTimer = 0;
            // 	}
            // }
            // //RED POWERUP
            // else if (startLevel.RedPowerUpActivate) {
            // 	startLevel.B1.setter_speed(5);
            // 	startLevel.RedpowerUpTimer++;

            // 	if (startLevel.RedpowerUpTimer >= 2500) {
            // 		startLevel.RedPowerUpActivate = false;
            // 		startLevel.B1.setter_speed(3);
            // 		startLevel.RedpowerUpTimer = 0;
            // 	}
            // }
        }
    }
    startLevel.BallMovement();

    glutSwapBuffers();   // do not modify this line..
    glutPostRedisplay(); // screen calls itself
}

/*This function is called (automatically) whenever any non-printable key (such
 * as up-arrow, down-arraw) is pressed from the keyboard
 *
 * You will have to add the necessary code here when the arrow keys are pressed
 * or any other key is pressed...
 *
 * This function has three argument variable key contains the ASCII of the key
 * pressed, while x and y tells the program coordinates of mouse pointer when
 * key was pressed.
 *
 * */

void NonPrintableKeys(int key, int x, int y)
{
    if (key
			== GLUT_KEY_LEFT /*GLUT_KEY_LEFT is constant and contains ASCII for left arrow key*/)
    {
        // what to do when left key is pressed...
    }
    else if (key
			== GLUT_KEY_RIGHT /*GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key*/)
    {
    }
    else if (key
			== GLUT_KEY_UP/*GLUT_KEY_UP is constant and contains ASCII for up arrow key*/)
    {
    }

    else if (key
			== GLUT_KEY_DOWN/*GLUT_KEY_DOWN is constant and contains ASCII for down arrow key*/)
    {
    }

    /* This function calls the Display function to redo the drawing. Whenever
     * you need to redraw just call this function*/

    glutPostRedisplay();
}

/*This function is called (automatically) whenever any printable key (such as
 * x,b, enter, etc.) is pressed from the keyboard This function has three
 * argument variable key contains the ASCII of the key pressed, while x and y
 * tells the program coordinates of mouse pointer when key was pressed.
 * */
void PrintableKeys(unsigned char key, int x, int y)
{
    if (key == 27 /* Escape key ASCII*/)
    {
        exit(1); // exit the program when escape key is pressed.
    }
    if (startLevel.level == 3)
    {
        if (key == 'w' || key == 'W')
        {
            startLevel.upperPaddle.setter_x(startLevel.upperPADDLE_X -
                                            1); // decrement x index by 1
            startLevel.upperPaddle.setter_y(startLevel.upperPADDLE_Y);
        }

        if (key == 'r' || key == 'R')
        {
            startLevel.upperPaddle.setter_x(startLevel.upperPADDLE_X +
                                            1); // increment x index by 1
            startLevel.upperPaddle.setter_y(startLevel.upperPADDLE_Y);
        }
    }

    glutPostRedisplay();
}

/*This function is called (automatically) whenever your mouse moves witin inside
 * the game window
 *
 * You will have to add the necessary code here for finding the direction of
 * shooting
 *
 * This function has two arguments: x & y that tells the coordinate of current
 * position of move mouse
 *
 * */
void MousePressedAndMoved(int x, int y) { glutPostRedisplay(); }

void MouseMoved(int x, int y)
{
    // making a paddle object that moves on mouse's movement
    if (x >= 20 && x <= 570)
    { // to prevent the paddle from going out of boundary
        startLevel.PADDLE_X = x * 34 / 690;
        startLevel.PADDLE_Y = 100 * 34 / 690;
    }
    glutPostRedisplay();
}

/*This function is called (automatically) whenever your mouse button is clicked
 * witin inside the game window
 *
 * You will have to add the necessary code here for shooting, etc.
 *
 * This function has four arguments: button (Left, Middle or Right), state
 * (button is pressed or released), x & y that tells the coordinate of current
 * position of move mouse
 *
 * */
void MouseClicked(int button, int state, int x, int y)
{

    if (button == GLUT_LEFT_BUTTON) // dealing only with left button
    {
        cout << GLUT_DOWN << " " << GLUT_UP << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON) // dealing with right button
    {
        cout << "Right Button Pressed" << endl;
    }
    glutPostRedisplay();
}
/*
 * our gateway main function
 * */
int main(int argc, char *argv[])
{

    int width = 690, height = 690; // i have set my window size to be 690x690

    InitRandomizer();      // seed the random number generator...
    glutInit(&argc, argv); // initialize the graphics library...
    glutInitDisplayMode(GLUT_DOUBLE |
                        GLUT_RGBA);    // we will be using color display mode
    glutInitWindowPosition(400, 200);  // set the initial position of our window
    glutInitWindowSize(width, height); // set the size of our window
    glutCreateWindow(
        "23i-2644 Ramalah Amir"); // set the title of our game window
    SetCanvasSize(width, height); // set the number of pixels...

    // Register your functions to the library,
    // you are telling the library names of function to call for different
    // tasks.
    // glutDisplayFunc(display); // tell library which function to call for
    // drawing Canvas.

    glutDisplayFunc(
        GameDisplay); // tell library which function to call for drawing Canvas.
    glutSpecialFunc(NonPrintableKeys); // tell library which function to call
                                       // for non-printable ASCII characters
    glutKeyboardFunc(PrintableKeys); // tell library which function to call for
                                     // printable ASCII characters
    // This function tells the library to call our Timer function after
    // 1000.0/FPS milliseconds...
    glutTimerFunc(5000.0, Timer, 0);

    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);    // Mouse
    glutMotionFunc(MousePressedAndMoved); // Mouse

    // now handle the control to library and it will call our registered
    // functions when it deems necessary...
    glutMainLoop();
    return 1;
}
#endif /* AsteroidS_CPP_ */
