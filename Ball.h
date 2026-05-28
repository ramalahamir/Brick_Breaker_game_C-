#include "util.h"
#include <iostream>
#include<string>
#include<cmath>
using namespace std;

class Ball {
	private: 
		int row;     
		int col;
		int X;
		int Y;
		int Xspeed;
		int Yspeed;
		bool extraBall;
		
	public:
		// stores the color code: Green: 1, Blue: 2, Red: 3, Pink: 4, Yellow: 5
		int color = 0;   // BONUS

		Ball () {   // setting the initial value for the original ball
			X = 345;
			Y = 140;
			row = convert2Index (Y); 
			col = convert2Index (X);
			Xspeed = 3;
			Yspeed = Xspeed;
			extraBall = false;
		}

		Ball (int x, int y) {   // parametrized constructor
			X = x;
			Y = y;
			row = convert2Index (Y); 
			col = convert2Index (X);
			Xspeed = 3;
			Yspeed = Xspeed;
		}
		
		Ball (const Ball &other) {   // copyConstructor for the powerup balls
			// changing the initial directions for the extra balls
			X = other.X + other.Xspeed*-1;   
			Y = other.Y  + other.Xspeed*-1;
			row = convert2Index (Y); 
			col = convert2Index (X);
			Xspeed = other.Xspeed;
			Yspeed = Xspeed;
			extraBall = true;
		}
		
 		int convert2Pixel (int num) {
 			return	(num*690)/34;    // converting back to pixels
 		} 
 		
 		int convert2Index (int num) {
 			return	(num*34)/690;    // converting back to pixels
 		} 
		
		void Display() {
			switch (color)
			{
			case 0:
				DrawCircle(X, Y, 10, colors[ANTIQUE_WHITE]);   // draw the Ball 
				break;
			case 1:
				DrawCircle(X, Y, 10, colors[SPRING_GREEN]);   // draw the Ball 
				break;	
			case 2:
				DrawCircle(X, Y, 10, colors[BLUE]);   // draw the Ball 
				break;		
			case 3:
				DrawCircle(X, Y, 10, colors[FIREBRICK]);   // draw the Ball 
				break;	
			case 4:
				DrawCircle(X, Y, 10, colors[DEEP_PINK]);   // draw the Ball 
				break;		
			case 5:
				DrawCircle(X, Y, 10, colors[GOLD]);   // draw the Ball 
				break;		
			}
		}
		
		int getter_row () {
			return row;
		}
		
		int getter_col () {
			return col;
		}

		void setter_row (int r) {
			row = r;
		}
		
		void setter_col (int c) {
			col = c;
		}

		void setter_speed (int num) {
			Xspeed = num;
			Yspeed = Xspeed;
		}

		void newPositionSetterAfterLivesisONE_row (int row) {
			this->row = row;
			Y = convert2Pixel(this->row);
			Yspeed *= -1;   // for going opposite to the paddle direction after becoming alive again
		}
		
		void newPositionSetterAfterLivesisONE_col (int col) {
			this->col = col;
			X = convert2Pixel(this->col);
		}
		
		void BallMovement(int PADDLE_X, int PADDLE_Y, int upperPADDLE_X, int upperPADDLE_Y, int Paddle_Length, int &lives, int level, int &PaddleColor, int &upperPaddleColor, bool durability, bool CollisionCheck = 0) {
			
			X += Xspeed; 	
			Y += Yspeed;
			
			row = convert2Index (Y); 
			col = convert2Index (X);	
			
			// BALL's MOVEMENT INFLUENCED BY COLLISIONS WITH WALLS AND BRICK COLLISION CHECK
			if ((row >= convert2Index(600) && level != 3) || CollisionCheck) {
				Yspeed *= -1;  // only change directions from the top row when its L1 or L2	
			}	

			  // CHECKING IF ITS NOT A POWER UP BALL
			  // CHECKING THIS IN Y BECAUSE IN INDEX THE VALUES ARE REPEATED PIXEL IS UNIQUE AT EACH POSITION!!	
			else if (level == 3 && row == convert2Index(600)) {
				// using this because of the redisplay problem
				if (lives == 2) {
					lives = 1;   // for level 3 don't change the direction and only lose a life
					color = 0;
				}	
				else if (lives == 1)
					lives = 0;
				//Yspeed *= -1;   //checking purposes
			}	
			 // CHECKING THIS IN Y BECAUSE IN INDEX THE VALUES ARE REPEATED PIXEL IS UNIQUE AT EACH POSITION!!	
			if (row == 0) {	// case for all levels 
				if (lives == 2) {
					lives = 1;   // for level 3 don't change the direction and only lose a life
					color = 0;
				}	 
				else if (lives == 1)
					lives = 0;	
				//Yspeed *= -1;	 // checking purposes
			}	
			if (col <= 0 || col >= 33)
				Xspeed *= -1;	

			// BALL's MOVEMENT INFLUENCED BY COLLISIONS WITH PADDLE
			if (collision(PADDLE_X, PADDLE_Y, Paddle_Length)) { 
				PaddleColor = color;  // becomes same color as the ball
				Yspeed *= -1;  // only change the row direction 
			}	

			if ((level == 3 && collision(upperPADDLE_X, upperPADDLE_Y, Paddle_Length))) {
				upperPaddleColor = color;
				Yspeed *= -1;  // only change the row direction 
			}					
		}
			
		bool collision (int x, int y, int objLength) {  // again x and y are indexes	
			for (int i = x; i < x+objLength; i++) {   // if the object spans over multiple indexes like paddle and brick
					if (i == col && y == row) {   // y-1 for smooth collision
						return true;  // if x y match the row col indices of the ball
					}
			}	
			return false;		
		}
};
