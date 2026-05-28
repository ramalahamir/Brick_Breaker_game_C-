#include "util.h"
#include <iostream>
#include<string>
#include<cmath>
#include<fstream>
using namespace std;

////////// THIS CLASS HANDLES THE BRICKS AND PADDLE BUT THE BALL IS TO REMAIN INDEPENDENT
///////// IN THE CONVERSION TO INDEX THE INDEXES ARE NOT REPRESENTING AN ACTUAL ARRAY ITS AN IMAGINARY DIVISION OF THE CANVAS!!


// MY HEADER FILES
#include "Paddle.h"
#include "Bricks.h"
#include "Ball.h"   
#include "powerUps.h"  

// I'll be using this structure to keep track of bricks info as due to redisplay the bricks are not able to retain their black \
states for more than a second 

struct BrickProperties {

	int row_index;
	int col_index;

	bool color = 1;  //storing state of color ON/Off
	// States Of color
	/*GREEN = BLUE = RED = PINK = YELLOW = 1
	  BLACK = 0*/

	int durability = 1;
};

// defining the static variable
//PowerUps* BrickProperties:: power = nullptr;

class Level {
	private:

		static int score;
		static int lives;
		static bool doItOnceCheck;
		int wallRowStart;
		int wallRowEnd;
		int wallColStart;
		int wallColEnd;
		
		// Brick arrays
		static GreenBricks *GreenBricksArray;
		static BlueBricks *BlueBricksArray;
		static RedBricks *RedBricksArray;
		static PinkBricks *PinkBricksArray;
		static YellowBricks *YellowBricksArray;
		Bricks *brickType;
		
		// each array index or size
		static int greenCount;
		static int blueCount;
		static int redCount;
		static int pinkCount;
		static int yellowCount;

		int StartRow;   // starting row for all patterns /NOTE TO SELF: the rows are backwards 34 to 0 \
						and the boundary begins at 29

		// Array for patterns of each level
		static BrickProperties levelonePattern[8][34];
		static BrickProperties leveltwoPattern[5][4][3];
		static BrickProperties levelthreePattern[17][34];
		
	public:

		/////////////////// PUBLIC DATA MEMBERS
		
		// paddle position controllers
		Paddle P1;
		int PADDLE_X = P1.getter_x();
		int PADDLE_Y = P1.getter_y(); 

		Paddle upperPaddle = P1;   // calling the copy constructor
		int upperPADDLE_X;
		int upperPADDLE_Y; 
	
		int level = 1;
		static Ball B1;    // to keep the state of ball the same i.e preventing the change in movement state

		static PowerUps *Power[10];  // at a time max 5 power ups are triggered
		static int powerIndex;

		bool CollisionCheck;
		int score_limit_levelOne;
		int score_limit_levelTwo;
		int score_limit_levelThree;
		
		static bool gameOverLevelOne;  // checks when to exit the game 
		static bool winsLevelOne; // the check that will handle when to run the next level
		static bool gameOverLevelTwo;  
		static bool winsLevelTwo; 
		static bool gameOverLevelThree;  
		static bool winsLevelThree;

	    bool durabilityCheck;

		bool GreenPowerUpActivate;
		bool BluePowerUpActivate;
		bool RedPowerUpActivate;
		bool PinkPowerUpActivate;
		bool YellowPowerUpActivate;

		char powerColor;
		static int GreenpowerUpTimer;
		static int PinkpowerUpTimer;
		static int BluepowerUpTimer;
		static int RedpowerUpTimer;

		////////////////////////////////////////////////////

		// constructor
		Level (int level = 1) {

			brickType = new Bricks;   // setting by default?;
			this->level = level;	

			score_limit_levelOne = 276;
		    score_limit_levelTwo = 123;
		    score_limit_levelThree = 241;

			// values for board setup
			wallRowStart = convert2Index (0);
			wallRowEnd = convert2Index (600);
			wallColStart = convert2Index (0);
			wallColEnd = convert2Index (680);

			StartRow = convert2Index(600);
			durabilityCheck = false;
		}

		///////////////// CONVERSION FUNCTIONS /////

		int convert2Pixel (int num) {
 			return	(num*690)/34;    // converting back to pixels
 		} 
 		
 		int convert2Index (int num) {
 			return	(num*34)/690;    // converting back to pixels
 		}
		
		////////////////////////////////////////////

		// DRAWING THE BOARD FOR LEVEL
		void board() {
			
			P1.setter_x(PADDLE_X); 
 			P1.setter_y(PADDLE_Y);

			upperPADDLE_X = upperPaddle.getter_x();
			upperPADDLE_Y = upperPaddle.getter_y();

			// fileHandling : continuously saving the current score
			ofstream writingScore ("highScore.txt", ios::out);
			writingScore << "HighScore: " << score << endl;
			writingScore.close();

			if (winsLevelOne && winsLevelTwo && winsLevelThree) {  // printing messege when user wins
				DrawString(60, 630, "USER WINS", colors[ANTIQUE_WHITE]);
			}	
			else {
				DrawString( 60, 630, "Level:  ", colors[ANTIQUE_WHITE]); 
				DrawString( 125, 630, Num2Str(level), colors[ANTIQUE_WHITE]); 
			}

			DrawString( 60, 660, "Brick Breaker", colors[ANTIQUE_WHITE]); 
			DrawString( 550, 660, "Score:  ", colors[ANTIQUE_WHITE]);       
			DrawString( 615, 660, Num2Str(score), colors[ANTIQUE_WHITE]);
			DrawString( 550, 630, "Lives:  ", colors[ANTIQUE_WHITE]);       
			DrawString( 615, 630, Num2Str(lives), colors[ANTIQUE_WHITE]);  
			
			for (int r = wallRowStart; r <= wallRowEnd; r++) {
				for (int c = wallColStart; c <= wallColEnd; c++) {
					if (r == wallRowStart || r == wallRowEnd || c == wallColStart || c == wallColEnd)
						DrawSquare(convert2Pixel(c) , convert2Pixel(r) , 20 ,colors[NAVY]);
					else	  
						DrawSquare(convert2Pixel(c) , convert2Pixel(r) , 22 ,colors[BLACK]);
				}
			}
		}
		
		void BrickCollisionChecks(int index, bool &color, char Brick, int row_index, int col_index, int durability/*, PowerUps *&power*/) {

			switch (Brick) {
				case 'G':
					CollisionCheck = GreenBricksArray[index].BrickCollision(B1.getter_row(), B1.getter_col(), score, color, durability);
					if (CollisionCheck)
						B1.color = 1;  // setting the color ball to green!
				break;
				
				case 'B':		
					CollisionCheck = BlueBricksArray[index].BrickCollision(B1.getter_row(), B1.getter_col(), score, color, durability);
					if (CollisionCheck)
						B1.color = 2;  // setting the color ball to blue!
				break;
				
				case 'R':	
					CollisionCheck = RedBricksArray[index].BrickCollision(B1.getter_row(), B1.getter_col(), score, color, durability);
					if (CollisionCheck)
						B1.color = 3;  // setting the color ball to red!
				break;
				
				case 'P':
					CollisionCheck = PinkBricksArray[index].BrickCollision(B1.getter_row(), B1.getter_col(), score, color, durability);
					if (CollisionCheck)
						B1.color = 4;  // setting the color ball to pink!
				break;
				
				case 'Y':
					CollisionCheck = YellowBricksArray[index].BrickCollision(B1.getter_row(), B1.getter_col(), score, color, durability);
					if (CollisionCheck)
						B1.color = 5;  // setting the color ball to yellow!
				break;
			}

			if(CollisionCheck) {

				// getting the durability that influences the movement of ball
				//durabilityCheck = (durability==0)?0:1;		

				// adjusting the position of ball after collision
				B1.BallMovement(PADDLE_X, PADDLE_Y, upperPADDLE_X, upperPADDLE_Y, P1.length, lives, level, P1.color, upperPaddle.color, durabilityCheck, CollisionCheck); 
				SettingOfBallAtLifeONE();

				// CHECKING THE WINNING CASES AFTER EACH COLLISION
				switch (level) {
					case 1:
						if (score >= score_limit_levelOne) {
							winsLevelOne = true;   // user passes to the next level
							level = 2;  // setting the level
							// resetting the values
							lives = 2;
							score = 0;
							B1.color = 0;
							// after winning the level clean all the brick arrays for a fresh start
							DeallocateMemory();
						}
						break;
					case 2:
						if (score >= score_limit_levelTwo) {
							winsLevelTwo = true;   // user passes to the next level
							level = 3;  // setting the level
							// resetting the values
							lives = 2;
							score = 0;
							B1.color = 0;
							// after winning the level clean all the brick arrays for a fresh start
							DeallocateMemory();
						}	
						break;
					case 3:
						if (score >= score_limit_levelThree)
							winsLevelThree = true;   // user wins the game
						break;		
				}

				// setting up of powerups start coordinates 
				if (powerIndex >= 10)   // preventing going out of bounds
					powerIndex = 0;
				switch (Brick)
				{
					case 'G':
						Power[powerIndex] = new GreenPowerUp();
						break;
					case 'B':
						Power[powerIndex] = new BluePowerUp();
						break;
					case 'R':
						Power[powerIndex] = new RedPowerUp();
						break;	
					case 'P':
						Power[powerIndex] = new PinkPowerUp();
						break;
					case 'Y':
						Power[powerIndex] = new YellowPowerUp();
						break;		
				}	
				Power[powerIndex]->powerup_row = row_index;
				Power[powerIndex]->powerup_col = col_index;
				powerIndex++;
				// color of the powerup is that of the brick!
				powerColor = Brick;
			}
		}	

		void SettingOfBallAtLifeONE () {
			if (lives == 1 && doItOnceCheck) {
				B1.newPositionSetterAfterLivesisONE_row(PADDLE_Y+1);
				B1.newPositionSetterAfterLivesisONE_col(PADDLE_X+3);
				doItOnceCheck = false;
			}
			//checking the gameover conditions
			else if (lives == 0 && level == 1) {
				gameOverLevelOne = true;
			}	
			else if (lives == 0 && level == 2) {
				gameOverLevelTwo = true;
			}	
			else if (lives == 0 && level == 3)
				gameOverLevelThree = true;	
		}

		void userLosesBoard () {
			for (int r = wallRowStart+10; r <= wallRowEnd-10; r++) {
				for (int c = wallColStart+10; c <= wallColEnd-10; c++) {
					if (r == wallRowStart+10 || r == wallRowEnd-10 || c == wallColStart+10 || c == wallColEnd-10)
						DrawSquare(convert2Pixel(c) , convert2Pixel(r) , 20 ,colors[NAVY]);
					else	  
						DrawSquare(convert2Pixel(c) , convert2Pixel(r) , 22 ,colors[BLUE]);
				}
			}
			DrawString(280, 320, "USER LOSES", colors[NAVY]);
			DrawString(250, 280, "HIGH SCORE: ", colors[NAVY]);
			DrawString(420, 280, Num2Str(score), colors[NAVY]);
			//usleep(3000000);
			//exit(0);
		}

		// for final level 3
		void USERWINS_Board () {
			for (int r = wallRowStart+10; r <= wallRowEnd-10; r++) {
				for (int c = wallColStart; c <= wallColEnd; c++) {
					if (r == wallRowStart+10 || r == wallRowEnd-10 || c == wallColStart || c == wallColEnd)
						DrawSquare(convert2Pixel(c) , convert2Pixel(r) , 20 ,colors[NAVY]);
					else	  
						DrawSquare(convert2Pixel(c) , convert2Pixel(r) , 22 ,colors[BLUE]);
				}
			}
			DrawString(200, 300, "USER WINS THE GAME!", colors[NAVY]);
		}

		void BallMovement () {
								
			B1.BallMovement(PADDLE_X, PADDLE_Y, upperPADDLE_X, upperPADDLE_Y, P1.length, lives, level, P1.color, upperPaddle.color, durabilityCheck);
			SettingOfBallAtLifeONE();
			B1.Display();
		}

		///////////////////////// LEVEL ONE //////////////////////////////////

		void levelOneDisplayPattern () {

		    // initializing				
			greenCount = 52;
			blueCount = 51;
			redCount = 51;
			pinkCount = 51;
			yellowCount = 51;	

			int row = StartRow;

			// due to these arrays being recreated my info is being lost even though they are meant to be static?
			GreenBricksArray = new GreenBricks [greenCount+1];
			BlueBricksArray = new BlueBricks [blueCount+1];
			RedBricksArray = new RedBricks [redCount+1];
			PinkBricksArray = new PinkBricks [pinkCount+1];
			YellowBricksArray = new YellowBricks [yellowCount+1];
					    
			for (int i = 0; i < 8; i++) { 
				for (int j = 0; j < 34; j+=2) {

					bool filled = false;	// for smooth filling

					// STORING THE RESPECTIVE INDEXES
					
					levelonePattern[i][j].row_index = row-i; 
					levelonePattern[i][j].col_index = j+2; 
					// starts from the second index to prevent making brick on the boundary
					
					// converting to pixels
					int y = convert2Pixel (row-i);
					int x = convert2Pixel (j+2); // adjusting the position of bricks
					
					int randomizer =  i * i + j;
					
					// setting controlled randomness of the brick display
					if (greenCount >= 0) {  // ensuring the bricks stay within bounds
						if (randomizer % 6 == 0|| randomizer == 0) {
							
							// calling setters
							GreenBricksArray[greenCount].setter_x(x);  
							GreenBricksArray[greenCount].setter_y(y); 

							//levelonePattern[i][j].durability = 1;  

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(greenCount, levelonePattern[i][j].color, 'G', levelonePattern[i][j].row_index, levelonePattern[i][j].col_index, levelonePattern[i][j].durability);
							brickType = &GreenBricksArray[greenCount];

							greenCount--;
							filled = true;
						}
					}
					if (blueCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
						if (randomizer % 4 == 0|| randomizer == 0) {
						
							BlueBricksArray[blueCount].setter_x(x);  
							BlueBricksArray[blueCount].setter_y(y); 

							//levelonePattern[i][j].durability = 3;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(blueCount, levelonePattern[i][j].color, 'B', levelonePattern[i][j].row_index, levelonePattern[i][j].col_index, levelonePattern[i][j].durability);
							brickType = &BlueBricksArray[blueCount];

							blueCount--;
							filled = true;
						}
					}
					if (redCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
						if (randomizer % 3 == 0|| randomizer == 0) {
							
							RedBricksArray[redCount].setter_x(x);  
							RedBricksArray[redCount].setter_y(y); 

							//levelonePattern[i][j].durability = 3;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(redCount, levelonePattern[i][j].color, 'R', levelonePattern[i][j].row_index, levelonePattern[i][j].col_index, levelonePattern[i][j].durability);
							brickType = &RedBricksArray[redCount];

							redCount--;
							filled = true;
						}
					}
					if (pinkCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
						if (randomizer % 2 == 0 || randomizer == 0) {
							
							PinkBricksArray[pinkCount].setter_x(x);  
							PinkBricksArray[pinkCount].setter_y(y); 

							//levelonePattern[i][j].durability = 2;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(pinkCount, levelonePattern[i][j].color, 'P', levelonePattern[i][j].row_index, levelonePattern[i][j].col_index, levelonePattern[i][j].durability);
							brickType = &PinkBricksArray[pinkCount];

							pinkCount--;
							filled = true;
						}
					}
					if (yellowCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds

							YellowBricksArray[yellowCount].setter_x(x);  
							YellowBricksArray[yellowCount].setter_y(y); 

							//levelonePattern[i][j].durability = 2;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(yellowCount, levelonePattern[i][j].color, 'Y', levelonePattern[i][j].row_index, levelonePattern[i][j].col_index, levelonePattern[i][j].durability);
							brickType = &YellowBricksArray[yellowCount];

							yellowCount--;
							filled = true;
					}
					filled = false;
					if (brickType != nullptr) {
						brickType->Display(levelonePattern[i][j].color);   // displaying the respective brick using polymorphism
					}	
					brickType = nullptr;
				}
			}
		}

		/////////////////////////  LEVEL TWO //////////////////////////

		void levelTwoPrintBox (int MajorRow, int BeginningSpaces, int &row) {  
		 // these loops print the individual BOXES
 			for (int i = 0; i < 4; i++) { 
				row--;
 				for (int j = 0; j < 3; j++) {
 					bool filled = 0;  // for smooth filling 

					// STORING THE RESPECTIVE INDEXES
					leveltwoPattern[MajorRow][i][j].row_index = row;
					leveltwoPattern[MajorRow][i][j].col_index = BeginningSpaces + (j*2+2); 
					
 					// starts from the second index to prevent making brick on the boundary
					
					// converting to pixels
					int y = convert2Pixel (row);
					int x = convert2Pixel (BeginningSpaces + (j*2+2)); // adjusting the position of bricks
		
					int randomizer =  i * i + j;
					
					// setting controlled randomness of the brick display
					if (greenCount >= 0) {  // ensuring the bricks stay within bounds
						if (randomizer % 2 == 1) {

							// calling setters
							GreenBricksArray[greenCount].setter_x(x);  
							GreenBricksArray[greenCount].setter_y(y); 

							//leveltwoPattern[MajorRow][i][j].durability = 1;
							
							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(greenCount, leveltwoPattern[MajorRow][i][j].color, 'G', leveltwoPattern[MajorRow][i][j].row_index, leveltwoPattern[MajorRow][i][j].col_index, leveltwoPattern[MajorRow][i][j].durability);
							brickType = &GreenBricksArray[greenCount];
  
							greenCount--;
							filled = true;
						}
					}
					if (blueCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
						if (randomizer % 3 == 0) {
						
							BlueBricksArray[blueCount].setter_x(x);  
							BlueBricksArray[blueCount].setter_y(y); 

							//leveltwoPattern[MajorRow][i][j].durability = 3;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(blueCount, leveltwoPattern[MajorRow][i][j].color, 'B', leveltwoPattern[MajorRow][i][j].row_index, leveltwoPattern[MajorRow][i][j].col_index, leveltwoPattern[MajorRow][i][j].durability);
							brickType = &BlueBricksArray[blueCount];

							blueCount--;
							filled = true;
						}
					}
					if (redCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
						if (randomizer % 3 == 1) {
						
							RedBricksArray[redCount].setter_x(x);  
							RedBricksArray[redCount].setter_y(y); 

							//leveltwoPattern[MajorRow][i][j].durability = 3;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(redCount, leveltwoPattern[MajorRow][i][j].color, 'R', leveltwoPattern[MajorRow][i][j].row_index, leveltwoPattern[MajorRow][i][j].col_index, leveltwoPattern[MajorRow][i][j].durability);
							brickType = &RedBricksArray[redCount];

							redCount--;
							filled = true;
						}
					}
					if (pinkCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
						if (randomizer % 2 == 0) {
							
							PinkBricksArray[pinkCount].setter_x(x);  
							PinkBricksArray[pinkCount].setter_y(y); 

							//leveltwoPattern[MajorRow][i][j].durability = 2;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(pinkCount, leveltwoPattern[MajorRow][i][j].color, 'P', leveltwoPattern[MajorRow][i][j].row_index, leveltwoPattern[MajorRow][i][j].col_index, leveltwoPattern[MajorRow][i][j].durability);
							brickType = &PinkBricksArray[pinkCount];

							pinkCount--;
							filled = true;
						}
					}
					if (yellowCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds

							YellowBricksArray[yellowCount].setter_x(x);  
							YellowBricksArray[yellowCount].setter_y(y); 

							//leveltwoPattern[MajorRow][i][j].durability = 2;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(yellowCount, leveltwoPattern[MajorRow][i][j].color, 'Y', leveltwoPattern[MajorRow][i][j].row_index, leveltwoPattern[MajorRow][i][j].col_index, leveltwoPattern[MajorRow][i][j].durability);
							brickType = &YellowBricksArray[yellowCount];

							yellowCount--;
							filled = true;
					}
					filled = false;
					if (brickType != nullptr) {
						brickType->Display(leveltwoPattern[MajorRow][i][j].color);   // displaying the respective brick using polymorphism
					}	
					brickType = nullptr;
				}
			}
		}

		void levelTwoDisplayPattern () {
			int row = StartRow;
			int BeginningSpaces = 0;	// handles the spacing before each box		

			// reinitializing for the upper loop			
			greenCount = 20;
			blueCount = 20;
			redCount = 20;
			pinkCount = 20;
			yellowCount = 20; 	

			// due to these arrays being recreated my info is being lost even though they are meant to be static?
			GreenBricksArray = new GreenBricks [greenCount+1];
			BlueBricksArray = new BlueBricks [blueCount+1];
			RedBricksArray = new RedBricks [redCount+1];
			PinkBricksArray = new PinkBricks [pinkCount+1];
			YellowBricksArray = new YellowBricks [yellowCount+1];

			// controls the major rows of the block arrow pattern
			int MajorRow = 0;
			// prints the upper half
			for (; MajorRow < 3; MajorRow++) {	
				levelTwoPrintBox (MajorRow, BeginningSpaces, row);
				BeginningSpaces += 4;	// handles the spacing before each box
			}

			//prints lower half 
			BeginningSpaces -= 4;
			for (; MajorRow < 5; MajorRow++) {	
				BeginningSpaces -= 4;	// handles the spacing before each box
				levelTwoPrintBox (MajorRow, BeginningSpaces, row);
			}
		}

		//////////////////////////// LEVEL THREE ////////////////////////		
		
		void levelThreecolumns (int col, int height, int startPoint, int endpoint, int i) {

			if (col >= 0) {
				// prints the spaces in between
				if (col+2 >= startPoint && col+2 <= endpoint) {
					if (brickType != nullptr) {
						brickType = new Bricks;
						brickType->Display(levelthreePattern[i][col].color);
						brickType = nullptr;
					}	
				}	
				else  {
					bool filled = false;	// for smooth filling

					// STORING THE RESPECTIVE INDEXES
					
					// changing row's value in memory aswell
					levelthreePattern[i][col].col_index = col+2; 
					levelthreePattern[i][col].row_index = height; 
					
					// starts from the second index to prevent making brick on the boundary
					
					// converting to pixels
					int y = convert2Pixel (height);
					int x = convert2Pixel (col+2); // adcolusting the position of bricks
				
					int randomizer =  i * i + col;
					
					// setting controlled randomness of the brick display
					if (greenCount >= 0) {  // ensuring the bricks stay within bounds
						if (randomizer % 6 == 0|| randomizer == 0) {
							
							// calling setters
							GreenBricksArray[greenCount].setter_x(x);  
							GreenBricksArray[greenCount].setter_y(y);   

							//levelthreePattern[i][col].durability = 1;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(greenCount, levelthreePattern[i][col].color, 'G', levelthreePattern[i][col].row_index, levelthreePattern[i][col].col_index, levelthreePattern[i][col].durability);
							brickType = &GreenBricksArray[greenCount];

							greenCount--;
							filled = true;
						}
					}
					if (blueCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
						if (randomizer % 4 == 0|| randomizer == 0) {
						
							BlueBricksArray[blueCount].setter_x(x);  
							BlueBricksArray[blueCount].setter_y(y); 

							//levelthreePattern[i][col].durability = 3;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(blueCount, levelthreePattern[i][col].color, 'B', levelthreePattern[i][col].row_index, levelthreePattern[i][col].col_index, levelthreePattern[i][col].durability);
							brickType = &BlueBricksArray[blueCount];

							blueCount--;
							filled = true;
						}
					}
					if (redCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
						if (randomizer % 3 == 0|| randomizer == 0) {
						
							RedBricksArray[redCount].setter_x(x);  
							RedBricksArray[redCount].setter_y(y); 

							//levelthreePattern[i][col].durability = 3;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(redCount, levelthreePattern[i][col].color, 'R', levelthreePattern[i][col].row_index, levelthreePattern[i][col].col_index, levelthreePattern[i][col].durability);
							brickType = &RedBricksArray[redCount];

							redCount--;
							filled = true;
						}
					}
					if (pinkCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
						if (randomizer % 2 == 0 || randomizer == 0) {
							
							PinkBricksArray[pinkCount].setter_x(x);  
							PinkBricksArray[pinkCount].setter_y(y); 

						//	levelthreePattern[i][col].durability = 2;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(pinkCount, levelthreePattern[i][col].color, 'P', levelthreePattern[i][col].row_index, levelthreePattern[i][col].col_index, levelthreePattern[i][col].durability);
							brickType = &PinkBricksArray[pinkCount];

							pinkCount--;
							filled = true;
						}
					}
					if (yellowCount >= 0 && filled == false) {  // ensuring the bricks stay within bounds
					
							YellowBricksArray[yellowCount].setter_x(x);  
							YellowBricksArray[yellowCount].setter_y(y); 

						//	levelthreePattern[i][col].durability = 2;

							// as the brick is displayed decide its color state based on collision
							BrickCollisionChecks(yellowCount, levelthreePattern[i][col].color, 'Y', levelthreePattern[i][col].row_index, levelthreePattern[i][col].col_index, levelthreePattern[i][col].durability);
							brickType = &YellowBricksArray[yellowCount];

							yellowCount--;
							filled = true;
					}

					filled = false;
					if (brickType != nullptr) {
						brickType->Display(levelthreePattern[i][col].color);   // displaying the respective brick using polymorphism
					}
					brickType = nullptr;	
			    }
				levelThreecolumns (col-2, height, startPoint, endpoint, i);   
			}
		}	

		void levelThreehollowDiamondpatternTop (int height, int col, int i, int counter = 9) {
			
			int startPoint = 0;
			int endPoint = 0;
			
			if (i >= 8) {  		// ensuring it stays within bounds	
				levelThreehollowDiamondpatternTop (height+1, col, i-1, counter-1);

				startPoint = col/2 - 2*counter;
				endPoint = 2*counter + col/2 + 1;

				levelThreecolumns (col, height, startPoint, endPoint, i);
			}
			return;
		}

		void levelThreehollowDiamondpatternBottom (int height, int col, int i, int counter = 8) {
			
			int startPoint = 0;
			int endPoint = 0;
			
			if (i >= 0) {
				
				startPoint = col/2 - 2*counter;
				endPoint = 2*counter + col/2 + 1;

				levelThreecolumns (col, height, startPoint, endPoint, i);
				levelThreehollowDiamondpatternBottom (height-1, col, i-1, counter-1);
			}
			return;
		}
	
		void levelThreeDisplayPattern () {

		    // reinitializing				
			greenCount = 33;
			blueCount = 32;
			redCount = 32;
			pinkCount = 32;
			yellowCount = 32;	

			// due to these arrays being recreated my info is being lost even though they are meant to be static?
			GreenBricksArray = new GreenBricks [greenCount+1];
			BlueBricksArray = new BlueBricks [blueCount+1];
			RedBricksArray = new RedBricks [redCount+1];
			PinkBricksArray = new PinkBricks [pinkCount+1];
			YellowBricksArray = new YellowBricks [yellowCount+1];

			levelThreehollowDiamondpatternTop (15, 32, 17);   // i controls the index
			levelThreehollowDiamondpatternBottom (14, 32, 7);
		}	

		void DeallocateMemory () {

			if (GreenBricksArray != nullptr) {
				delete []GreenBricksArray;
				GreenBricksArray == nullptr;
			}	
			if (BlueBricksArray != nullptr)	{
				delete []BlueBricksArray;
				BlueBricksArray == nullptr;
			}	
			if (RedBricksArray != nullptr) {
				delete []RedBricksArray;
				RedBricksArray == nullptr;
			}	
			if (PinkBricksArray != nullptr)	{
				delete []PinkBricksArray;
				PinkBricksArray == nullptr;
			}	
			if (YellowBricksArray != nullptr) {	
				delete []YellowBricksArray;	
				YellowBricksArray == nullptr;
			}		
		}

		~Level () {
			// for Brick Arrays
			DeallocateMemory();
			//deallocating the pointer
			for (int i = 0; i < powerIndex; i++) {
				if (Power[i] != nullptr) {
					delete []Power[i];
					Power[i] = nullptr;
				}	
			}	
		}
};

// initializing static members
bool Level::gameOverLevelOne = false;
bool Level::gameOverLevelTwo = false;
bool Level::gameOverLevelThree = false;

bool Level::winsLevelOne = false;
bool Level::winsLevelTwo = false;
bool Level::winsLevelThree = false;

Ball Level::B1;
int Level::score = 0;
int Level::lives = 2;
bool Level::doItOnceCheck = true;

 PowerUps* Level::Power[10] = {nullptr};
 int Level::powerIndex = 0;

GreenBricks* Level::GreenBricksArray = nullptr;
BlueBricks* Level::BlueBricksArray = nullptr;
RedBricks* Level::RedBricksArray = nullptr;
PinkBricks* Level::PinkBricksArray = nullptr;
YellowBricks* Level::YellowBricksArray = nullptr;

int Level::greenCount = 0;
int Level::blueCount = 0;
int Level::redCount = 0;
int Level::pinkCount = 0;
int Level::yellowCount = 0;

int Level::PinkpowerUpTimer = 0;
int Level::GreenpowerUpTimer = 0;
int Level::BluepowerUpTimer = 0;
int Level::RedpowerUpTimer = 0;

BrickProperties Level::levelonePattern[8][34] = {};
BrickProperties Level::leveltwoPattern[5][4][3] = {};
BrickProperties Level::levelthreePattern[17][34] = {};

