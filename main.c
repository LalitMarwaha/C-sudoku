#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

bool unUsedInRow(int board[9][9],int i,int num){
	for(int j=0;j<9;++j){
		if(board[i][j]==num) return false;
	}
	return true;
}

bool unUsedInCol(int board[9][9],int j,int num){
	for(int i=0;i<9;++i){
		if(board[i][j]==num) return false;
	}
	return true;
}

bool unUsedInBox(int board[9][9],int rowstart,int colstart,int num){
	for(int i=0;i<3;++i){
		for(int j=0;j<3;++j){
			if(board[rowstart+i][colstart+j]==num) return false;
		}
	}
	return true;
}

bool isSafe(int board[9][9],int i,int j,int num){
	return unUsedInRow(board,i,num) && unUsedInCol(board,j,num) && unUsedInBox(board,i - i % 3, j - j % 3, num);
}

void fillBox(int board[9][9],int row,int col){
	int num;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            do {
                num = (rand() % 9) + 1;
            } while (!unUsedInBox(board,row, col, num));
            board[row + i][col + j] = num;
        }
    }
}

void fillDiagonal(int board[9][9]){
	for(int i=0;i<9;i+=3){
		fillBox(board,i,i);
	}	
}

bool fillRemaining(int board[9][9],int i,int j){
	
	if(j>=9 && i<8){
		i = i + 1;
        j = 0;
	}

	if (i >= 9 && j >= 9) return true;

	if(i<3){
		if(j<3) j=3;
	}

	else if(i<6){
		if (j == (int)(i / 3) * 3) j = j + 3;
	}

	else {
        if (j == 6) {
            i = i + 1;
            j = 0;
            if (i >= 9) return true;
        }
    }

	for (int num = 1; num <= 9; num++) {
        if (isSafe(board,i, j, num)) {
            board[i][j] = num;
            if (fillRemaining(board,i, j + 1)) return true;
            board[i][j] = 0;
        }
    }

	return false;
}

void removeDigits(int board[9][9],int count) {
    while (count != 0) {
        int cellId = rand() % (81);
        int i = cellId / 9;
        int j = cellId % 9;
        if (board[i][j] != 0) {
            board[i][j] = 0;
            count--;
        }
    }
}

void printboard(int board[9][9]){
	printf("\n");

	for(int i=0;i<9;++i){
		for(int j=0;j<9;++j){
			printf("%d ",board[i][j]," ");
		}
		printf("\n");
	}

}

/*void saveToFile(int board[9][9], char* filename) {
    FILE *f = fopen(filename, "w");
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            fprintf(f, "%d ", board[i][j]);
        }
        fprintf(f, "\n");
    }
    fclose(f);
}*/

void saveToCSV(int board[9][9], char* filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: Could not open file %s for writing.\n", filename);
        return;
    }

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            
            fprintf(fp, "%d", board[i][j]);

            if (j < 8) {
                fprintf(fp, ",");
            }
        }
        
        fprintf(fp, "\n");
    }

    fclose(fp);
    printf("Successfully exported to %s\n", filename);
}
int main(){
	srand(time(0));
	bool running=true;
	
	int board[9][9]={0};
	int playboard[9][9];

	printf("Phase1\n");
	fillDiagonal(board);
	printboard(board);
	printf("Full Sudoku board\n");
	fillRemaining(board,0,3);
	printboard(board);

	for (int i = 0; i < 9; i++) {
    	for (int j = 0; j < 9; j++) {
        	playboard[i][j] = board[i][j];
    	}
	}

	printf("Puzzle");
	removeDigits(playboard,15);
	printboard(playboard);

	char* puzzle = "sudoku_puzzle.csv";
	char* solution="solution.csv";
	saveToCSV(playboard,puzzle);
	saveToCSV(board,solution);

	printf("Program stopped.\n");	
	return 0;
}
