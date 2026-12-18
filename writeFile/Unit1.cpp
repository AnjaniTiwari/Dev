//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include <iostream.h>
#include <fstream>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormCreate(TObject *Sender)
{
	int x;
	ofstream fout;
	AnsiString file = "MaxInit.txt";
	fout.open(file.c_str(), std::ios::trunc);
	for(int i = 0; i <= 100; ++i) {
		fout << i;
		Sleep(100);
	}
	fout.close();

}
//---------------------------------------------------------------------------
