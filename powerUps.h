#include "util.h"
#include <iostream>
#include<string>
#include<cmath>
using namespace std;

class PowerUps {
    protected:
        int powerup_X;
		int powerup_Y;
		float powerup_speedY;
		static int counter;

    public:
    ////////////////// PUBLIC POWER UP BRICK DATA MEMBERS 
		
        int powerup_row;
		int powerup_col;
		bool stoppingBecauseCollided;
        
	///////////////////////////

        PowerUps() {
            powerup_row = 0;
			powerup_col = 0;
            powerup_X = convert2Pixel(powerup_col);
            powerup_Y = convert2Pixel(powerup_row);
            powerup_speedY = 0.1;
			stoppingBecauseCollided = false;
        }

        int convert2Pixel (int num) {
 			return	(num*690)/34;    // converting back to pixels
 		} 
 		
 		int convert2Index (int num) {
 			return	(num*34)/690;    // converting back to pixels
 		} 

        bool powerUp_TriggerActivater() {  
			// activates on specific collisions
			counter ++;
			if (counter % 2 == 1)
				return true;	
			return false;	
		}

        bool collisionWithPaddle (int x, int y, int objLength, char powerColor, bool &GreenPowerUpActivate, bool &BluePowerUpActivate, bool &RedPowerUpActivate, bool &PinkPowerUpActivate, bool &YellowPowerUpActivate) {  // again x and y are indexes	
			for (int i = x; i < x+objLength; i++) {   // if the object spans over multiple indexes like paddle and brick
					if (i == powerup_col && y+1 == powerup_row) {   // y-1 for smooth collision

						// activating the power up triggers
						switch (powerColor)
						{
						case 'G':
							GreenPowerUpActivate = true;
							break;
						case 'B':
							BluePowerUpActivate = true;
							break;
						case 'R':
							RedPowerUpActivate = true;
							break;
						case 'P':
							PinkPowerUpActivate = true;
							break;
						case 'Y':
							YellowPowerUpActivate = true;
							break;				
						}

						return true;  // if x y match the row col indices of the ball
					}
			}	
			return stoppingBecauseCollided;  // else return the previous state of collision! 		
		}

        void powerUpMovement () {

			// the power up object falls down
			powerup_Y = convert2Pixel(powerup_row);
			powerup_X = convert2Pixel(powerup_col);

			powerup_Y -= powerup_speedY;

			// again now stores the new value
            powerup_row = convert2Index(powerup_Y);

            if (stoppingBecauseCollided || powerup_row == 0){
				// if it collides with the paddle stop the movement or hits the last row of the canvas
				powerup_speedY = 0;
                powerUpDisplay(0);
			}
			else {
				powerUpDisplay(1);
			}
		}

		virtual void powerUpDisplay (bool color) {
            // polymorphism purposes
		}

		// virtual void powerUpActivate (bool activate) {
		// 	// polymorphism purposes
		// }
};

int PowerUps::counter = 0;

class GreenPowerUp : public PowerUps {
    public:
        void powerUpDisplay (bool color){
			powerup_Y = convert2Pixel(powerup_row);
			if (color)
				DrawTriangle(powerup_X, powerup_Y, powerup_X+20, powerup_Y, powerup_X+10, powerup_Y+20, colors[SPRING_GREEN]);
		}
};

class BluePowerUp : public PowerUps {
    public:
        void powerUpDisplay (bool color) {
			powerup_Y = convert2Pixel(powerup_row);
			if (color)
				DrawCircle(powerup_X, powerup_Y, 10, colors[BLUE]);
		}
};

class RedPowerUp : public PowerUps {
	private:
		int shape[2][2];
    public:
        void powerUpDisplay (bool color) {
			// setting of the coordinates 
			for (int i = 0; i < 2; i++) {
				shape[i][0] = powerup_col + i;
				shape[i][1] = powerup_row;
			}
			// now displaying the rectangle 
			if (color) {
				for (int i = 0; i < 2; i++) {
					int x = convert2Pixel (shape[i][0]);
					int y = convert2Pixel (shape[i][1]);
					DrawRectangle(x, y, 22, 20, colors[FIREBRICK]);
				}
			}		
		}
};

class PinkPowerUp : public PowerUps {
    public:
        void powerUpDisplay (bool color) {
			powerup_Y = convert2Pixel(powerup_row);
			if (color)
				DrawSquare(powerup_X, powerup_Y, 20, colors[DEEP_PINK]);
		}
};

class YellowPowerUp : public PowerUps {
    public:
        void powerUpDisplay (bool color) {
			powerup_Y = convert2Pixel(powerup_row);
			if (color)
				DrawSquare(powerup_X, powerup_Y, 20, colors[GOLD]);
		}
};