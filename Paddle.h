#include "util.h"
#include <iostream>
#include<string>
#include<cmath>
using namespace std;

class Paddle {
	private: 
		int **paddleSquares;        // an array storing the paddle boxes
		int col;
		int row;
	public:

		int length;
		// stores the color code: Green: 1, Blue: 2, Red: 3, Pink: 4, Yellow: 5
		int color = 0;   // BONUS

		Paddle () {  // setting the initial state
			col = convert2Index (300); 
			row = convert2Index (100);
			length = 6;

			paddleSquares = new int *[length];
			for (int i = 0; i < length; i++) {
				paddleSquares[i] = new int [2];
			}

			for (int i = 0; i < length; i++) {   // setting the x indexes because y is constant for all
				paddleSquares[i][0] = col;
				paddleSquares[i][1] = row;
				col++;   // increment the index of x by 1
			}
		}

		Paddle (const Paddle& other) {  // setting the initial state of the L3 PADDLE
			col = convert2Index(300); 
			row = convert2Index(520);  // only the height of two paddle changes
			length = other.length;

			paddleSquares = new int *[length];
			for (int i = 0; i < length; i++) {
				paddleSquares[i] = new int [2];
			}

			for (int i = 0; i < length; i++) {   // setting the x indexes because y is constant for all
				paddleSquares[i][0] = col;
				paddleSquares[i][1] = row;
				col++;   // increment the index of x by 1
			}
		}
		
		void setter_x(int col) {
			paddleSquares = new int *[length];
			for (int i = 0; i < length; i++) {
				paddleSquares[i] = new int [2];
			}
			for (int i = 0; i < length; i++) {   // setting the x indexes 
				if (paddleSquares[i] != nullptr) {
					paddleSquares[i][0] = col;
					col++;   // increment the index of x by 1
				}
			}
		}
		
		void setter_y(int row) {
			for (int i = 0; i < length; i++) {   // y is constant for all
				if (paddleSquares[i] != nullptr) {
					paddleSquares[i][1] = row;
				}	
			}
		}

		int getter_x() {
			return paddleSquares[0][0];  // return the very first index X
		}
		
		int getter_y() {
			return paddleSquares[0][1];  // return the very first index Y
		}
		
 		int convert2Pixel (int num) {
 			return	(num*690)/34;    // converting back to pixels
 		} 
 		
 		int convert2Index (int num) {
 			return	(num*34)/690;    // converting back to pixels
 		} 
		
		void Display() {
			int x, y;
			for (int i = 0; i < length; i++) {
				x = convert2Pixel (paddleSquares[i][0]);
				y = convert2Pixel (paddleSquares[i][1]);	
				switch (color)
				{
				case 0:
					DrawSquare(x, y, 20, colors[BLUE]);   // draw the paddle  
					break;
				case 1:
					DrawSquare(x, y, 20, colors[SPRING_GREEN]);   // draw the paddle 
					break;	
				case 2:
					DrawSquare(x, y, 20, colors[BLUE]);   // draw the paddle 
					break;		
				case 3:
					DrawSquare(x, y, 20, colors[FIREBRICK]);   // draw the paddle 
					break;	
				case 4:
					DrawSquare(x, y, 20, colors[DEEP_PINK]);   // draw the paddle 
					break;		
				case 5:
					DrawSquare(x, y, 20, colors[GOLD]);   // draw the paddle 
					break;		
				}
			}
		}

		~ Paddle () {
			for (int i = 0; i < length; i++) {
				delete[]paddleSquares[i];
			}
			delete []paddleSquares;
		}
};