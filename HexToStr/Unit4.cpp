//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit4.h"
#include <stdlib.h>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm4 *Form4;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
	: TForm(Owner)
{
}




char* hToS(const char* str) {

}

AnsiString hexToString(const AnsiString &hexStr) {
	AnsiString str_data = "";
	for(int i = 1; i <= hexStr.Length(); i+=2)
		str_data += (char)StrToInt("0x" + hexStr.SubString(i, 2));
	return str_data;
}

AnsiString HexToStr(const AnsiString& hex_data) {
	AnsiString str_data = "";
	int len = hex_data.Length();
	char ch;
	int index = 0, i;
	char* str = (char*)calloc(len+1, sizeof(char));

	memcpy(str, hex_data.c_str(), len);

	for(i = 0; i <= len; i+=2) {
		ch = 0;
		if(str[i+1] >= '0' && str[i+1] <= '9')
			ch += str[i+1] - '0';
		else
			ch += (str[i+1] - 'A');

		if(str[i] >= '0' && str[i] <= '9')
			ch += ((str[i] - '0') * 16);
		else
			ch += ((str[i] - 'A') * 16);

		str[index++] = ch;
	}
	str[index] = '\0';
	str_data.SetLength(index);
	for(i = 0; i < index; i++)
		str_data[i+1] = str[i];
	free(str);

	return str_data;
}
//---------------------------------------------------------------------------
void __fastcall TForm4::FormCreate(TObject *Sender)
{
	AnsiString hex_data = "30820AF4A1820050";
	AnsiString str_data = HexToStr(hex_data);
	hex_data = "";
}
//---------------------------------------------------------------------------
