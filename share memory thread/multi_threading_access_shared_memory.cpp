//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "multi_threading_access_shared_memory.h"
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
#define m_size 10
int memory[m_size];
short count;
bool RUN = true;
unsigned long thread_id[3];
short thread_no[] = {1, 2, 3};
HANDLE hMutex;
short m_index = 0;

unsigned long __stdcall input_thread(void* arg) {
	short thread_no = *(short*)arg;
	AnsiString str;
	short m_index = 0;
	while(true) {
		while(RUN) {
			while(count == m_size);
			memory[m_index] = m_index + 1;
			str.printf("Input Thread %d memory[%d] = %d", thread_no, m_index, memory[m_index]);
			Form1->Memo1->Lines->Add(str);
			++m_index;
			m_index = m_index%m_size;
			++count;
		}
	}
}

unsigned long __stdcall output_thread(void* arg) {
	short thread_no = *(short*)arg;
	int value;
	AnsiString str;
	while(true) {
		while(RUN) {
			while(count == 0);
			WaitForSingleObject(hMutex, INFINITE);
			value = memory[m_index];
			memory[m_index] = 0;
			--count;
			str.printf("Output Thread %d memory[%d] = %d", thread_no, m_index, value);
			if(thread_no == 2)
				Form1->Memo2->Lines->Add(str);
			else
				Form1->Memo3->Lines->Add(str);
			++m_index;
			m_index = m_index%m_size;
            ReleaseMutex(hMutex);

		}
	}
}

void __fastcall TForm1::FormCreate(TObject *Sender)
{
	hMutex = CreateMutex(NULL, FALSE, NULL);
	CreateThread(NULL, NULL, &input_thread, &thread_no[0], NULL, &thread_id[0]);
	CreateThread(NULL, NULL, &output_thread, &thread_no[1], NULL, &thread_id[1]);
	CreateThread(NULL, NULL, &output_thread, &thread_no[2], NULL, &thread_id[3]);
    btn1->Caption = "CLICK";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::btn1Click(TObject *Sender)
{
	if(RUN)
		RUN = false;
	else
    	RUN = true;
}
//---------------------------------------------------------------------------
