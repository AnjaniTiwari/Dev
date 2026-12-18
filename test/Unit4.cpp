//---------------------------------------------------------------------------

#include <vcl.h>
#include <stdio.h>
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


//AnsiString temp = "";
#define DEBUG
#ifdef __cplusplus
AnsiString temp = "cplusplus";
#endif

#ifndef DEBUG
AnsiString temp = "";
#ifdef _WIN32
AnsiString temp = "Windows32.";
#elif defined(__linux__)
AnsiString temp = "LinuxOS.";
#elif defined(__APPLE__)
AnsiString temp = "macOS.";
#endif
#endif


AnsiString mtemppath = "D:\\AnjaniTiwari\\trupti\\vodaAlu\\Etsi_multi_instance\\Voda_ALU_X2_ETSI\\Debug\\Temp_CDR", file_name = "AB";

 unsigned short set_len_old(unsigned char* packet,
			 unsigned short* c_index,
			 unsigned int len) {

	short j = 1;
	unsigned short check = *c_index, count = 1;
	while(len) {
		if(j++ == 1) {
			packet[*c_index] += (unsigned char)len%0x10;
		}
		else {
			packet[*c_index] += (unsigned char)((len%0x10)*0x10);
			j = 1;
			--(*c_index);
			count++;
		}
		len/=0x10;

	}
	if(*c_index == check) {
		--(*c_index);
		count++;
	}
	return count;
}

 unsigned short set_len(unsigned char* packet,
			 unsigned short* c_index,
			 unsigned int len) {

	short j = 1;
	unsigned short check = *c_index, count = 0;
	while(len) {
		if(j++ == 1) {
        	count++;
			packet[*c_index] += (unsigned char)len%0x10;
			if(len/0x10 == 0) {
				--(*c_index);
				break;
			}
		}
		else {
			packet[*c_index] += (unsigned char)((len%0x10)*0x10);
			j = 1;
			--(*c_index);
		}
		len/=0x10;

	}
	return count;
}


void function(void* ptr) {
	Form4->Memo1->Lines->Add(IntToStr((int)ptr));
}
//---------------------------------------------------------------------------
void __fastcall TForm4::FormActivate(TObject *Sender)
{
//	int pac_len;
//	AnsiString pattern = mtemppath + "\\" + file_name + "*";
//	try {
//		pac_len = 0;
//		if(pac_len > 0) {
//            pac_len = pac_len+1;
//		}
//		else {
//			goto lbl_Movefile;
//		}
//	}
//	catch(Exception& E) {
//    	Memo1->Lines->Add(E.Message);
//	}
//	lbl_Movefile:

//	AnsiString str, str2;
//	str2.sprintf("%s", "Date Time, Calls count, Initiated Fanout, Total Answered Fanout, Total Initiated fanout, In 10min Answerd fanout, In 10min Initiated fanout,Max X2 Calls,Max initiated Fanout,Buffer occupied,Server\n");
//	str.sprintf("%s", "Date Time,\
//Calls count,\
//Initiated Fanout,\
//Total Answered Fanout,\
//Total Initiated fanout,\
//In 10min Answerd fanout,\
//In 10min Initiated fanout,\
//Max X2 Calls,\
//Max initiated Fanout,\
//Buffer occupied,\
//Server\n");





}
//---------------------------------------------------------------------------
void __fastcall TForm4::FormCreate(TObject *Sender)
{
	char str[10];
	char str2[100];
	int x;
	try {
		int x = x/0;
	} catch (Exception &E) {
		AnsiString err = E.Message;
		Memo1->Lines->Add(err);
	}
}
//---------------------------------------------------------------------------

