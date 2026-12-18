//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit4.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm4 *Form4;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
	: TForm(Owner)
{
}
void run_process(void) {
	int* ptr;
	for(int i = 0; i < 1000; i++) {
		*ptr = i + 10;

	}
}

void add(int* num) {
    ++(*num);
}
//---------------------------------------------------------------------------
void __fastcall TForm4::FormCreate(TObject *Sender)
{
	int sum = 0;
//	for(int i = 0; i < 10; i++)
//		add(&sum);
	run_process();
}
//---------------------------------------------------------------------------
