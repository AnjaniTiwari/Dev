//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}


unsigned char keep_alive_packet[] = { 0x30, 0x3D, 0xA1, 0x35, 0x80, 0x07, 0x04, 0x00, 0x02, 0x02, 0x05, 0x01, 0x0E, 0x81, 0x01, 0x2D,
									  0x82, 0x02, 0x2D, 0x2D, 0xA3, 0x09, 0xA0, 0x03, 0x80, 0x01, 0x2D, 0x82, 0x02, 0x49, 0x54, 0x84,
									  0x01, 0x00, 0x85, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
									  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x88, 0x01, 0x02, 0xA2, 0x04,
									  0xA2, 0x02, 0x83, 0x00 };
//---------------------------------------------------------------------------
HANDLE h_file;
void create_file_if_not_exist(const char* file_path) {
	h_file = CreateFile(file_path,
						GENERIC_WRITE,
						0,
						NULL,
						OPEN_ALWAYS,
						FILE_ATTRIBUTE_NORMAL,
						NULL);
	if(h_file == INVALID_HANDLE_VALUE) {
		Form1->Memo1->Lines->Add("File not created.\n");
	}
	else {
		if(GetLastError() == ERROR_ALREADY_EXISTS)
			Form1->Memo1->Lines->Add("File Already created.\n");
		else
			Form1->Memo1->Lines->Add("File created.\n");
		CloseHandle(h_file);
	}
}

void __fastcall TForm1::FormCreate(TObject *Sender)
{
  AnsiString path = "";
  path = ExtractFilePath(Application->ExeName) + "file\\";
  if(!DirectoryExists(path))
  	ForceDirectories(path);
  path = path +  + "test.txt";
  TDateTime c_time = Now() + EncodeTime(5, 30, 0, 0);
  AnsiString time = FormatDateTime("yyyymmddhhmmss.zzz", Now());
  for(unsigned short i = 1; i <= 18; ++i) {
		keep_alive_packet[35 + i] = time[i];
    	create_file_if_not_exist(path.c_str());
  }

  Memo1->Lines->Add(time);
}
//---------------------------------------------------------------------------
