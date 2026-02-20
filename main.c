#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

int is_safe_in_box(int board[9][9], int rowStart, int colStart, int num) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[rowStart + i][colStart + j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void fill3grid(int board[9][9]){
	for(int i=0;i<9;i+=3){
		
		for(int row=0;row<3;++row){
			for(int col=0;col<3;++col){
				int num;

				do{
					num=(rand()%9)+1;
				}
				while(!is_safe_in_box(board,i,i,num));
				board[i + row][i + col] = num;
			}
		}	
	}
}

/*void fillremaining(int board[9][9]){
	
}*/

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
	bool running=true;
	
	int board[9][9]={0};
	fill3grid(board);
	printboard(board);
	/*int board[9][9]=
	{
		{0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0}
	};*/

	/*while(running)
	{	
		printf("\n");

		for(int i=0;i<9;++i){
			for(int j=0;j<9;++j){
				printf("%d ",board[i][j]," ");
			}
			printf("\n");
		}

		printf("Enter a command: ");

		char input[100];
		char cmd[10],arg1[5];
		int val;

		if(fgets(input, sizeof(input), stdin)){
			input[strcspn(input, "\n")] = '\0';

			int found = sscanf(input, "%s %s %d", cmd, arg1, &val);

			if (found == 3) {
				int i=arg1[0]-'a';
				int j=arg1[1]-'1';
				int value=val;
				board[i][j]=value;
				printf("Full command: %s on %s with value %d\n", cmd, arg1, val);
			}
			else if (found == 2) {
				printf("Partial: Command %s with arg %s\n", cmd, arg1);
			}
			else if (found == 1) {
				if(strcmp(cmd,"exit")==0){
					running=false;
				}
				printf("Single: Just the command %s\n", cmd);
			}
			else{
				printf("You entered: %s", input);
			}
		}	
	}*/

	printf("Program stopped.\n");	
	return 0;
}
