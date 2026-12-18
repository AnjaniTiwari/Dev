#include <stdio.h>
#include <stdarg.h>

enum Type { INT, CHAR, FLOAT };

void printMix(int num, ...) {
    int i;
	va_list args;
	va_start(args, num);

	for(i = 0; i < num; i++) {
		enum Type type = va_arg(args, enum Type);
		switch(type) {
			case INT:
				printf("Int %d\n", va_arg(args, int));
				break;
			case CHAR:
				printf("Char %c\n", va_arg(args, int));
				break;
			case FLOAT:
				printf("Float %2f\n", va_arg(args, float));
		}
	}
}

int main() {
	printMix(3, 1, 'A', 1.87);
	getch();
	return 0;
}
