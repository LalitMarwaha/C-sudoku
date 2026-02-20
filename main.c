#include <stdio.h>
#include <string.h>
int main(){
	bool running=true;

	int board[9][9]=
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
	};

	while(running)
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
	}
	printf("Program stopped.\n");	
	return 0;
}
