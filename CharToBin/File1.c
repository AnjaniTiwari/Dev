#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
char* CharToBin(char* data, unsigned int len, char* binArray) {
	int i, index = 0, in;
	char bin;
	for(i = 0; i < len; i++) {
		bin = data[i];
		index = ((i+1) * 8)-1;
		in = index - 7;
		while(bin && (index >= in)) {
		   binArray[index--] = (bin&1) ? '1' : '0';
		   bin>>=1;
		}
		while(index >= in) {
			binArray[index--] = '0';
		}
	}
	index = i * 8;
	binArray[index] = '\0';
	memcpy(&binArray[0], &binArray[2], index-2);
	binArray[index-2] = '\0';
}

void BinToInt(char* bin_data, int b_len, int c_toc, char* hex_data) {
	int i, j, index = 0, count, c_index;
	hex_data[index++] = (char)c_toc;
	for(i = 7; i <= b_len; i+=7) {
		hex_data[index] = '\0';
		count = 0;
		c_index = (index*7) - 7;
		for(j = i; j >= c_index; j--) {
			if(bin_data[j] & 1)
				hex_data[index]+=pow(2, count++);
			else
				count++;
		}
		index++;
	}
	hex_data[index] = '\0';
}

void BTOI(char* bin_data, int b_len, int c_toc, char* hex_data) {
	int i, j, index = 0;
	char temp[9] = {'\0'};
	hex_data[index++] = (char)c_toc;

	for(i = 0; i <= b_len; i+=8) {
		memcpy(temp, &bin_data[i], 8);
		hex_data[index++] = strtol(temp, NULL, 2);
	}
}

int main() {
  char* data = "ñðÍ3,OkDôè¼i†úBéb.`$bf&àˆ";
  int c_len, c_toc;
  char hex_data[100]= {'\0'};
  char binArray[500] =  {'\0'};
  CharToBin(data, strlen(data), &binArray);
  c_len = strlen(binArray);
  c_toc = 32;
  BTOI(binArray, c_len, c_toc, hex_data);

  getch();
  return 0;
}

/*
	char arr[] = "10001000 11100001";
	hex_data[100] = {'\0'};
	int i, j = 1;
	for(i = 0; i < len; i++) {
		hex_data[j] = arr[i] & 1 ? 1 : 0;
		hex_data[j] << 1;
	}

*/
