//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include <process.h>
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
int value;
CRITICAL_SECTION cs;
void value_add() {
	++value;
}

void run1( void *lpParam ) {
	for(int i = 0; i < 10; i++) {
    	EnterCriticalSection(&cs);
		Form1->Memo1->Lines->Add(IntToStr(value));
		++value;
		LeaveCriticalSection(&cs);
		//		Sleep(100);
//		value_add();
	}
}

void run2( void *lpParam ) {
	for(int i = 0; i < 10; i++) {
		EnterCriticalSection(&cs);
		Form1->Memo1->Lines->Add(IntToStr(value));
		++value;
		LeaveCriticalSection(&cs);
		//        Sleep(100);
//		value_add();
	}
}

void __fastcall TForm1::FormCreate(TObject *Sender)
{
	InitializeCriticalSection(&cs);
	_beginthread(&run1,0,0);
	_beginthread(&run2,0,0);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormClose(TObject *Sender, TCloseAction &Action)
{
	DeleteCriticalSection(&cs);
}
//---------------------------------------------------------------------------
