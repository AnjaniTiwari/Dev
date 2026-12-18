//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include <process.h>
#include<stdio.h>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
#define STATUS_MUTEX_SIZE 300
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
AnsiString fileProcess;
int inst;
HANDLE status_mutex[STATUS_MUTEX_SIZE];

void thread(void* par){
	if(inst == 1)
		new_x2[0].amr = 1;
	while(new_x2[0].amr == 0);
	for(int i = 0; i < 300; ++i) {
		if(new_x2[i].status == 0) {
			new_x2[i].status = 2;
			Sleep(10);
			Form1->Memo1->Lines->Add("Call Latch " + IntToStr(i));
		}
	}
}

void thread_func(void* par){
	for(int i = 0; i < 300; ++i) {
    	WaitForSingleObject(status_mutex[i], INFINITE);
		if(new_x2[i].status == 0) {
			Sleep(1);
			if(new_x2[i].status == 2) {
				Form1->Memo1->Lines->Add("Critical section " + IntToStr(i) + " status : " + IntToStr(new_x2[i].status));
                ReleaseMutex(status_mutex[i]);
				continue;
			}
			new_x2[i].status = 2;
			Form1->Memo1->Lines->Add("Call Latch " + IntToStr(i) + " status : " + IntToStr(new_x2[i].status));
			ReleaseMutex(status_mutex[i]);
			Sleep(1);
		}
	}
}

void __fastcall TForm1::FormCreate(TObject *Sender)
{
	for(int i = 1; i <= ParamCount(); i++) {
		if(ParamStr(i).Pos("/fileProcess:") > 0)
			fileProcess = ParamStr(i).SubString(14, ParamStr(i).Length());
		else if ( ParamStr(i).Pos("/inst:") > 0)
			inst = (unsigned short)StrToInt(ParamStr(i).SubString(7,ParamStr(i).Length()));
	}

	HANDLE MapHandle = OpenFileMapping(FILE_MAP_ALL_ACCESS,
										  False,
										  "temp");
	if(MapHandle!=0)
		Memo1->Lines->Add("OpenFileMapping inst: " + IntToStr(inst));

	else {
		MapHandle = CreateFileMapping(INVALID_HANDLE_VALUE,
									  NULL,
									  PAGE_READWRITE,
									  0,
									  sizeof(x2data)*300,
									  "temp");
		Memo1->Lines->Add("CreateFileMapping inst: " + IntToStr(inst));
	}

		new_x2 = (x2data *) MapViewOfFile(MapHandle,
									  FILE_MAP_ALL_ACCESS,
									  0,
									  0,
									  sizeof(x2data)*300);


    AnsiString log_str, mutex_name = "STATUS_MUTEX";
	char status_mutex_name[25] = {'\0'};


	for(int i = 0; i < STATUS_MUTEX_SIZE; i++) {
		sprintf(status_mutex_name, "%s%d", mutex_name.c_str(), i+1);
		status_mutex[i] = OpenMutex(SYNCHRONIZE, FALSE, status_mutex_name);
		if(status_mutex[i] == NULL) {
			status_mutex[i] = CreateMutex(NULL, FALSE, status_mutex_name);
			if(status_mutex[i] == NULL) {
				log_str.sprintf("Failed CreateMutex STATUS_MUTEX[%d] Created inst %d", i, inst);
				Memo1->Lines->Add(log_str);
			}else {
				log_str.sprintf("CreateMutex STATUS_MUTEX[%d] open inst %d", i, inst);
				Memo1->Lines->Add(log_str);
			}
		}
		else {
				log_str.sprintf("OpenMutex STATUS_MUTEX[%d] open inst %d", i, inst);
				Memo1->Lines->Add(log_str);
		}
	}

	unsigned long timer = _beginthread(thread_func, 0, NULL);

}
