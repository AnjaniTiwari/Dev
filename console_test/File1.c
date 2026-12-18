#include <stdio.h>
#include <conio.h>

int main() {
	char call_data[2][2][60] = 	{ 	{
										{"Anjani Tiwari"},
										{"9819650714"}
									},
									{
										{"Kamal Ravi"},
										{"9876543210"}
									}
								};

	char(*ptr)[2][60] = call_data;  //call_data[0][1]
	char* str = ptr[1][0];
	int i, j;
	printf("Helooooooooooooooooooooooooooooooooooooooooooo\n");
	for(i = 0; i < 2; i++) {
		printf("user:   %s\n", str);
		printf("number: %s\n", ptr[i][1]);
	}

	getch();
	return 0;
}
