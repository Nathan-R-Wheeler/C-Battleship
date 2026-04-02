/*
 * Name: Nathan Wheeler
 * Professor: Ranasinghe
 * Class: COS135
 * Date: 3/27/26
 * Program: Terminal Battleship Game (SKELETON CODE)
 * Description: This program will run a single player version of the hit game Battleship using a 2d array and random number generation.
 *              The user will enter coordinates in a letter number format, and decide if they want to shoot there, where the grid will reveal a hit or a miss.
 *              There is also a bomb, which will destroy a 3x3 grid (9 tiles).
 *              The game ends when all of the computer's ships have been sunk.
 * 
 */

// TODO: NOT ALLOWED OTHER C LIBRARIES
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// TODO: MUST USE THESE CONSTANT VARIABLES
// TODO: GENERALIZE YOUR DESIGN
// TODO: FOR EXAMPLE, YOU CAN CHANGE NUMBER OF BOMBS ALLOWED BY CHANGING 'BOMBS' CONSTANT VARIABLE VALUE
#define SIZE 6        // Board size
#define SHIPS 5       // Number of ships
#define BOMBS 2       // Number of bombs

// Function declarations
void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
void placeShips(char board[SIZE][SIZE]);
int alreadyGuessed(int row, int col, char board[SIZE][SIZE]);
int isShip(int row, int col, char board[SIZE][SIZE]);
int useBomb(int centerRow, int centerCol, char shipBoard[SIZE][SIZE], char userBoard[SIZE][SIZE]);
// TODO: YOU MUST AT LEAST USE THESE FUNCTIONS
// TODO: YOU MAY SLIGHTLY MODIFY PARAMETERS OR RETURN TYPES OF THESE FUNCTIONS
// TODO: FEEL FREE TO ADD MORE FUNCTIONS BASED ON YOUR DESIGN

// MAIN GAME LOGIC
int main() {
    char userBoard[SIZE][SIZE];
    char shipBoard[SIZE][SIZE];
    int row, col;
    int hits = 0;
    int numBombs = BOMBS;
    char userInput = ' ';
    int attempts = 0;
    // TODO: DEFINE MORE VARIABLES BASED ON YOUR DESIGN NEEDS

    srand(time(NULL)); // random seed

    // TODO: CALL initializeBoard
    	initializeBoard(userBoard);
	initializeBoard(shipBoard);
	placeShips(shipBoard);
	
    printf("Welcome to Terminal Battleship!\n");
    // TODO: CALL displayBoard
    // TODO: GAME LOOP - MAY BE A WHILE OR DO/WHILE LOOP (E.G., while (hits < SHIPS))
    // TODO: IN THE LOOP, READ USERS INPUTS AND HANDLE g, b, and q OPTIONS
    
	do{	
		//print the board at the start of each turn to update
		displayBoard(userBoard);

		//newline for clarity
		putchar('\n');
		//prompt the user for input
		//
		printf("Press ""G"" for guess, or ""B"" for bomb, or ""Q"" to quit! (Bombs: %d \n",numBombs );
		scanf(" %c", &userInput);

		//if the user enters an input, count the attempt
		attempts++;

		//if user choses bomb
		if (userInput == 'B' || userInput == 'b'){

			if(numBombs > 0){			
		       		//get the coordinate of the bomb from the user
		       		printf("Please enter the coordinate of the bomb: \n");
		       		scanf("%d %d", &row, &col);

				//check if the input is within range
				if((row <= 5) && (col <= 5)){

					//check to see if the coordinate has been shot
					if(alreadyGuessed(row, col, userBoard) == 1){
					printf("You already Bombed here!\n");
					}else{

		       
						//call the bombing function
						int bombHits = useBomb(row, col, shipBoard, userBoard);
			
						//count the hits by bombs
		       	
						hits += bombHits;
		       				if(bombHits > 0){
		       					printf("HIT!!! You blew %d ship(s) to Smithereens!!!\n", bombHits);
		       				}else{
		       					printf("The bomb missed!! What a waste! \n");
		       				}
		    		


		       				//used a bomb, one less
		       				numBombs--;
					}

				//check how many bombs are left
				}else if(numBombs <= 0){
					printf("You are out of bombs!\n");
				}		
			}else if(userInput > 5 || userInput < 0){
				printf("The coordinates %d %d are out of range!\n", row, col);
				attempts--;
			}

		//If the user guesses	
		}else if(userInput == 'G' || userInput == 'g'){
			printf("Please emter the shot coordinate: \n");
			scanf("%d %d",&row ,&col);

			//check to see if the input is within range
			if((row <= 5) && (col <= 5)){

				//check to see if the coordinate has been hit
				if(alreadyGuessed(row, col, shipBoard) == 1){
			
					printf("You already chose this coordinate!\n");
				}else{
					//it has not already been shot at, shoot at it
				
					//check to see if the selected coordinate is a ship
					if (isShip(row, col, shipBoard) == 1){

						//if it is a ship, mark an X
                                       		 userBoard[row][col] = 'X';
                                        	shipBoard[row][col] = '~';
                                       		 hits++;
                                	}else{
                                	//Its a miss
					
						//if the board does not have an X, there was no S
                                        	if(userBoard[row][col] != 'X') {
                                                
						//show the miss on the userboard
                                                	userBoard[row][col] = 'O';

                                        	}




					}
				}
			}else if (userInput > 5 || userInput < 0){
				//the user input was out of range
				printf("Error, %d %d is out of range\n", row, col);
				attempts--;
			}
		//if the user choses to quit
		}else if(userInput == 'Q' || userInput == 'q'){
			printf("Sorry to see you go!\n");
			return 0;
		//if the user enters not q, g, or b
		}else if((userInput != 'B' || userInput != 'b') || (userInput != 'G' || userInput != 'g') || (userInput != 'q' || userInput != 'Q')){
			printf("Invalid input, Please choose from the choices!\n");
			attempts--;
		}

		//if user choses regular

	

	}while(hits < 5);    
    
    
    


    printf("\nCongratulations! All ships sunk in %d attempts.\n", attempts);

    return 0;
}

// Initialize board with '~'
void initializeBoard(char board[SIZE][SIZE]) {
    // TODO: FILL BOARD WITH '~' AND RANDOM SHIPS
    
    //iterate through the array and place the water symbols
    for (int i = 0; i < SIZE; i++){

	    //print the row numbers
	    //printf("%d ", i);

    	for (int j = 0; j < SIZE; j++){
		
		board[i][j] = '~';	
	}
	putchar('\n');
    }

    //now place the ships on the board
    //var for how many ships have been put on board
    /*int placedShips = 0;

    //loop through and place ships
    while (placedShips < SHIPS){
    	//make variables for the row and column the shipt are placed at
	int row = rand() % SIZE;
       	int col = rand() % SIZE;

	//check to make sure there are no duplicates
	if(board[row][col] == '~'){
		board[row][col] = 'S';
		placedShips++;
	}
    }

    printf("\n \n \n NEW BOARD \n");
    for(int i = 0; i < SIZE; i++){
    	for(int j = 0; j < SIZE; j++){
		printf("%c ", board[i][j]);
	}
	putchar('\n');
    }*/
}

//place the ships on the hidden array
void placeShips(char board[SIZE][SIZE]){
	//now place the ships on the board
    //var for how many ships have been put on board
    int placedShips = 0;

    //loop through and place ships
    while (placedShips < SHIPS){
        //make variables for the row and column the shipt are placed at
        int row = rand() % SIZE;
        int col = rand() % SIZE;

        //check to make sure there are no duplicates
        if(board[row][col] == '~'){
                board[row][col] = 'S';
                placedShips++;
        }
    }

    /*printf("\n \n \n SHIP BOARD: \n");
    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
                printf("%c ", board[i][j]);
        }
        putchar('\n');
    }*/

}


// Display the board
void displayBoard(char board[SIZE][SIZE]) {
    // TODO: PRINT ROW AND COLUMN NUMBERS
    // TODO: PRINT EACH CELL ~ OR X OR 0
     //formatting buffer for the column numbers
        printf("  ");

        //Print the row of column numbers
        for (int top = 0; top < SIZE; top ++){
                printf("%d ", top);
        }
        putchar('\n');

        //iterate through the array
    for (int i = 0; i < SIZE; i++){

            //print the row numbers
            printf("%d ", i);
        for (int j = 0; j < SIZE; j++){
                //display the board
                printf("%c ", board[i][j]);
        }
        putchar('\n');
    }

}

// Check if cell already guessed
int alreadyGuessed(int row, int col, char board[SIZE][SIZE]) {
    // TODO: RETURN 1 IF 'X' ELSE '0'
    if((board[row][col] == 'X' || board[row][col] == 'O') && board[row][col] != '~'){
	    //if it has an X or O already
    	return 1;
    }
    else{
	    //have not guessed there
    	return 0;
    }
}

// Check if ship is at cell
int isShip(int row, int col, char board[SIZE][SIZE]) {
    // TODO: RETURN 1 IF SHIP EXISTS IN THE CORDINATES, ELSE 0
    if(board[row][col] == 'S'){
	    //we have a hit!!
	    return 1;

    
    }else{
	    //then we missed
    	return 0;
    }
}

// Bomb hits 3x3 area
int useBomb(int centerRow, int centerCol, char shipBoard[SIZE][SIZE], char userBoard[SIZE][SIZE]) {
    // TODO: LOOP centerRow-1 to centerRow+1 and centerCol-1 to centerCol+1
    // TODO: CHECK BOUNDARIES
    // TODO: SKIP ALREADY GUESSED CELLS
    // TODO: MARK HITS/MISSES
    // TODO: UPDATE/RETURN HITS COUNT
	
	


	//make a var to track number of hits
	int hits = 0;

	//loop throuth the 3x3 array
	for(int i = centerRow - 1; i <= centerRow + 1; i++){
		for(int j = centerCol - 1; j <= centerCol + 1; j ++){
				
			//check to see if we are in the boundary of the game board
			if( ( (i >= 0) && (i < SIZE) ) && ( (j >= 0) && (j < SIZE) ) ){
			//if a ship is found on the shipBoard, we take it off and replace with X
				//for hits
				if (isShip(i, j, shipBoard) == 1){
					userBoard[i][j] = 'X';
					shipBoard[i][j] = '~';
					hits++;
				}else{
				//Its a miss
					if(userBoard[i][j] != 'X') {
						//show the miss
						userBoard[i][j] = 'O';

					}
				}
			}
		}
	}
	//return the amount of hits
	return hits;
}

// TODO: OTHER FUNCTIONS TO ADD
