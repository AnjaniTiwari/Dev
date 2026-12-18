#include <stdio.h>
#include <stdlib.h>
char* hex_to_char_arr(char* data, int data_len) {
	int i;
	char value;
	char* hex_arr = (char*)calloc((data_len*2)+1, sizeof(char));
	if(hex_arr != NULL) {
		for(i = 0; i < data_len*2; i+=2) {
			value = data[i];
			hex_arr[i+1] = value%0x10;
			value/=0x10;
			hex_arr[i] = value%0x10;
		}
	}
	return hex_arr;
}

unsigned short set_len(unsigned char* packet,
			 unsigned short* c_index,
			 unsigned int len) {

	short j = 1;
	unsigned short check = *c_index, count = 0, len1;
	if(len == 0) {
		--(*c_index);
		count = 1;
	}
	while(len) {
		if(j++ == 1) {
			count++;
			packet[*c_index] += (unsigned char)len%0x10;
			if(len/0x10 == 0) {
				--(*c_index);
				len1 = (unsigned short)packet[(*c_index)];
				break;
			}
		}
		else {
			packet[*c_index] += (unsigned char)((len%0x10)*0x10);
			j = 1;
			len1 = (unsigned short)packet[(*c_index)];
			--(*c_index);
		}
		len/=0x10;

	}
	return count;
}

int main() {
	unsigned char data[100] = {'\0'};
	unsigned short x = 99, len = 255;

	char data1[] = {0x00, 0x3d, 0x46, 0xa5, 0xc2 ,0x43, 0xcf, 0x8f};
//	int data_len = sizeof(data)/sizeof(data[0]);
//	char* hex_arr = hex_to_char_arr(data, data_len);
//    char arr[] = "00\x3d\x46\xa5\xc2\x43\xcf\x8f";
//	int i;
//	for(i = 0; i < (data_len*2)+1; ++i) {
//		printf("%", hex_arr[i]);
//	}

	len+=set_len(data, &x, len);
	printf("%u", len);
	getch();
	return 0;
}
