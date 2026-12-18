#include <stdio.h>
#include <conio.h>




int main() {
	FILE *file = NULL;
	long c_pos;
    int f_size;
	file = fopen("sound.wav", "wb");
	c_pos = ftell(file);
	fseek(file, 0, SEEK_END);
	f_size = ftell(file);
	fseek(file, c_pos, SEEK_SET);
	fseek(file, 5, SEEK_SET);
	fwrite(&f_size, sizeof(f_size), 1, file);
	fclose(file);
    return 0;
}
