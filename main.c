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

void printboard(int board[9][9]){
	printf("\n");

	for(int i=0;i<9;++i){
		for(int j=0;j<9;++j){
			printf("%d ",board[i][j]," ");
		}
		printf("\n");
	}

}

int main(){
	srand(time(0));
	bool running=true;
	
	int board[9][9]={0};
	fillDiagonal(board);
	printboard(board);

	printf("Program stopped.\n");	
	return 0;
}
