//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit4.h"
#include <SyncObjs.hpp>
#include <Classes.hpp>

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm4 *Form4;
int share_variable;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
	: TForm(Owner)
{
}

int a = 1;

class MyThread : public TThread
{
	public:
	   MyThread(bool CreateSuspended=false): TThread(CreateSuspended){

	   }
	private:
		void __fastcall MyThread::abc()
		{
		   a = a+1;
		   Form4->Memo1->Lines->Add(IntToStr(a));
		}
		void __fastcall MyThread::Execute()
		{
			while(a==100){
			Synchronize(&abc);
		}
}
};






void __fastcall TForm4::Button1Click(TObject *Sender)
{
	MyThread *th = new MyThread(true);

	th->Resume();
	th->WaitFor();
	delete th;
}



//---------------------------------------------------------------------------

