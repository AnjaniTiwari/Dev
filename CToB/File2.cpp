//---------------------------------------------------------------------------

#include <vcl.h>
#include <iostream>
#include <string.h>



void CharToBin(char* data, int d_len, char* bin_data) {
   int i = 0, j;
   int index = 0;
   char s[3] = {'\0'};
   const char lookup[16][5] =	{	{"0000"}, {"0001"}, {"0010"}, {"0011"},
									{"0100"}, {"0101"}, {"0110"}, {"0111"},
									{"1000"}, {"1001"}, {"1010"}, {"1011"},
									{"1100"}, {"1101"}, {"1110"}, {"1111"}
								};

	while(i < d_len) {
		j = 0;
		std::sprintf(s,"%.2x", (unsigned char)data[i++]);
		do {
			if(s[j] >= 0x30 && s[j] <= 0x40) {
				strcpy(&bin_data[index], lookup[(s[j] - 0x30)]);
			}
			else if(s[j] >= 0x61 && s[j] <= 0x66) {
				strcpy(&bin_data[index], lookup[(s[j] - 0x57)]);
			}
			index += 4;
		}while(++j <= 1);
	}
}

void ref_arr(char (&data)[], )



int main() {
	char* data = "ñðÍ3,OkDôè¼i†úBéb.`$bf&àˆ";
	char bin_data[400] = {'\0'};
	CharToBin(data, strlen(data), bin_data);
	std::system("PAUSE");
}
//---------------------------------------------------------------------------
