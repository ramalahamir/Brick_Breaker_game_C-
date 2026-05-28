#include "util.h"
#include <iostream>
#include<string>
#include<cmath>
using namespace std;

class Bricks {
	protected: 
		 int x;
		 int y;
		 int row;
		 int col;
		 int BrickSquares[2][2];
		 int brickScore;

	public:

		Bricks () {
			x = 0;
			y = 0;
			row = 0;
			col = 0;
			brickScore = 1;
		}
		
		void setter_x(int x) {
			col = convert2Index (x);
			for (int i = 0; i < 2; i++) {   // setting the x indexes 
				BrickSquares[i][0] = col;
				col++;   // increment the index of x by 1
			}
		}
		
		void setter_y(int y) {
			for (int i = 0; i < 2; i++) {   // setting the y indexes // col remains the same 
				row = convert2Index (y);
				BrickSquares[i][1] = row;
			}
		}

		int getter_row(){
			return BrickSquares[0][1];
		}

		int getter_col(){
			return BrickSquares[0][0];
		}
		
 		int convert2Pixel (int num) {
 			return	(num*690)/34;    // converting back to pixels
 		} 
 		
 		int convert2Index (int num) {
 			return	(num*34)/690;    // converting back to pixels
 		} 
 		
 		bool BrickCollision(int BALL_Y, int BALL_X, int &score, bool &color, int &durability) {
			
			if (color == 0)    // if already out it will be ignored by the collider/ball
				return false;
			
			// each brick spans over 2 indexes so checking if any one collides with the ball	
			for (int i = 0; i < 2; i++) {   

				// checking by converting the index to pixel this way it only changes the durability once!
				if (BrickSquares[i][0] == BALL_X && BALL_Y == BrickSquares[i][1]) {
					 
					if (durability == 3)
						durability = 2;
					else if (durability == 2)
						durability = 1;	
					else if (durability == 1)
						durability = 0;	

					//cout << "\nbricks durability: " << durability;
					if (durability == 0) {
						color = 0;   // making the color state off
						score += brickScore;
						//cout << "\nbrick x: " << BrickSquares[i][0] << "\tbrick y: " << BrickSquares[i][1];
					}
					
					return true;  // if indexes matched // for ball movement send true at the bare minimum \
                    of indexes being matched
				}
			}
			return false;  
		}	

		virtual void Display(bool &color) {
			if (color == 0)
				DrawRectangle(x, y, 22, 20, colors[BLACK]);
			// polymorphism purposes
		}     
};

class GreenBricks : public Bricks {
	public:
		GreenBricks () {
			x = 0;
			y = 0;
			row = 0;
			col = 0;
			brickScore = 1;
		}
		
		GreenBricks (int x, int y) {
			this->x = x;
			this->y = y;
			row = convert2Index (y);
			col = convert2Index (x);
			for (int i = 0; i < 2; i++) {   // setting the x indexes because y is constant for all
				BrickSquares[i][0] = col;
				BrickSquares[i][1] = row;
				col++;   // increment the index of x by 1
			}
			brickScore = 1;
		}
		
		void Display(bool &color) {
			for (int i = 0; i < 2; i++) {
				int x = convert2Pixel (BrickSquares[i][0]);
				int y = convert2Pixel (BrickSquares[i][1]);
				if (i == 0) 
					x += 2;  // for making spaces between bricks for presentation

				if (color == 1)	 // if color state is ON
					DrawRectangle(x, y, 22, 20, colors[SPRING_GREEN]);   // draw the Bricks	
				//else 
				//	DrawRectangle(x, y, 22, 20, colors[BLACK]);
			}
		}	
};

class BlueBricks : public Bricks {
	public:
		BlueBricks () {
			x = 0;
			y = 0;
			row = 0;
			col = 0;
			brickScore = 3;
		}
		BlueBricks (int x, int y) {
			this->x = x;
			this->y = y;
			row = convert2Index (y);
			col = convert2Index (x);
			for (int i = 0; i < 2; i++) {   // setting the x indexes because y is constant for all
				BrickSquares[i][0] = col;
				BrickSquares[i][1] = row;
				col++;   // increment the index of x by 1
			}
			brickScore = 3;
		}
		void Display(bool &color) {
			for (int i = 0; i < 2; i++) {
				int x = convert2Pixel (BrickSquares[i][0]);
				int y = convert2Pixel (BrickSquares[i][1]);
				if (i == 0) 
					x += 2;  // for making spaces between bricks for presentation

				if (color == 1)	 // if color state is ON
					DrawRectangle(x, y, 22, 20, colors[BLUE]);   // draw the Bricks	
				else 
					DrawRectangle(x, y, 22, 20, colors[BLACK]);
			}
		}	
};

class RedBricks : public Bricks {
	public:
		RedBricks () {
			x = 0;
			y = 0;
			row = 0;
			col = 0;
			brickScore = 3;
		}
		RedBricks (int x, int y) {
			this->x = x;
			this->y = y;
			row = convert2Index (y);
			col = convert2Index (x);
			for (int i = 0; i < 2; i++) {   // setting the x indexes because y is constant for all
				BrickSquares[i][0] = col;
				BrickSquares[i][1] = row;
				col++;   // increment the index of x by 1
			}
			brickScore = 3;
		}
		void Display(bool &color) {
			for (int i = 0; i < 2; i++) {
				int x = convert2Pixel (BrickSquares[i][0]);
				int y = convert2Pixel (BrickSquares[i][1]);
				if (i == 0) 
					x += 2;  // for making spaces between bricks for presentation

				if (color == 1)	 // if color state is ON
					DrawRectangle(x, y, 22, 20, colors[FIREBRICK]);    // draw the Bricks	
				else 
					DrawRectangle(x, y, 22, 20, colors[BLACK]);
			}
		}
};

class PinkBricks : public Bricks {
	public:
		PinkBricks () {
			x = 0;
			y = 0;
			row = 0;
			col = 0;
			brickScore = 2;
		}
		PinkBricks (int x, int y) {
			this->x = x;
			this->y = y;
			row = convert2Index (y);
			col = convert2Index (x);
			for (int i = 0; i < 2; i++) {   // setting the x indexes because y is constant for all
				BrickSquares[i][0] = col;
				BrickSquares[i][1] = row;
				col++;   // increment the index of x by 1
			}
			brickScore = 2;
		}
		void Display(bool &color) {
			for (int i = 0; i < 2; i++) {
				int x = convert2Pixel (BrickSquares[i][0]);
				int y = convert2Pixel (BrickSquares[i][1]);
				if (i == 0) 
					x += 2;  // for making spaces between bricks for presentation

				if (color == 1)	 // if color state is ON
					DrawRectangle(x, y, 22, 20, colors[DEEP_PINK]);    // draw the Bricks	
				else 
					DrawRectangle(x, y, 22, 20, colors[BLACK]);
			}
		}
};

class YellowBricks : public Bricks {
	public:
		YellowBricks () {
			x = 0;
			y = 0;
			row = 0;
			col = 0;
			brickScore = 2;
		}
		YellowBricks (int x, int y) {
			this->x = x;
			this->y = y;
			row = convert2Index (y);
			col = convert2Index (x);
			for (int i = 0; i < 2; i++) {   // setting the x indexes because y is constant for all
				BrickSquares[i][0] = col;
				BrickSquares[i][1] = row;
				col++;   // increment the index of x by 1
			}
			brickScore = 2;
		}
		void Display(bool &color) {
			for (int i = 0; i < 2; i++) {
				int x = convert2Pixel (BrickSquares[i][0]);
				int y = convert2Pixel (BrickSquares[i][1]);
				if (i == 0) 
					x += 2;  // for making spaces between bricks for presentation

				if (color == 1)	 // if color state is ON
					DrawRectangle(x, y, 22, 20, colors[GOLD]);    // draw the Bricks	
				else 
					DrawRectangle(x, y, 20, 20, colors[BLACK]);	
			}
		}
};
