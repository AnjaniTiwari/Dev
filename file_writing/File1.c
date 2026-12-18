#include <stdio.h>
#include <conio.h>
#include <windows.h>

int main() {
	FILE* fp = fopen("D:\\AnjaniTiwari\\trupti\\vodaAlu\\Etsi_multi_instance\\Voda_ALU_X2_ETSI\\Debug\\Temp_CDR\\AB\\ABtest.txt","wb");
    int i;
	if(fp == NULL) {
		printf("file not open.\n");
		return 1;
	}
	else {
		while(1) {
			fputs("0000000000000000000000", fp);
			fflush(fp);
			Sleep(100);
		}
	}
	fclose(fp);
	return 0;
}
