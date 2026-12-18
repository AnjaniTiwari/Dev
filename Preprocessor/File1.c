#include <stdio.h>

#define debug



int main() {
	#ifdef debug
		printf("Debug mode on.\n");
	#else
		printf("Debug mode off.\n");
	#endif
	getch();
	return 0;
}
