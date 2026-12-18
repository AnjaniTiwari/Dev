///---------------------------------------------------------------------------

#pragma hdrstop

#include <iostream>
#include <String>
//---------------------------------------------------------------------------

#pragma argsused


void remove_char(char* str, char ch) {
	short i = 0, j = 0;
	while(str[j] != '\0') {
		if(str[j+1] != ch) {
			str[i] = str[j+1];
			i++;
		}
		j++;
	}
}

int _tmain(int argc, _TCHAR* argv[])
{
	using namespace std;
    char str[] = "-123--4-56--7-";
	string abc;
	remove_char(str, '-');
//	char data[4]={10,11,12,13};
//
//	char temp[10]={0};
//	sprintf(temp,"%02.2X %02.2X %02.2X %02.2X",data[0],data[1],data[2],data[3]);
//	abc = temp;
//
//	cout << abc;
//	abc.

//	abc.sprintf("%02.2X %02.2X %02.2X %02.2X",data[0],data[1],data[2],data[3]);


	return 0;
}
//---------------------------------------------------------------------------
