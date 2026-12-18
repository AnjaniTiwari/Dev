//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include <stdio.h>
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
int inst;
void WriteLog(AnsiString str) {
		try {
			HANDLE log_file;
			DWORD written;
			char fname[300] = {'\0'};
			AnsiString apppath, newpath, date, datetme;
			int len;
            AnsiString str_buf = FormatDateTime("yyyymmdd-hhmmsszzz", Now()) + ": " + str + "\r\n";
			apppath = ExtractFilePath(Application->ExeName);
			newpath = apppath + "X2_Logs";
			if (!DirectoryExists(newpath)) {
				ForceDirectories(newpath);
			}
			date = FormatDateTime("yyyymmdd", Now());
			apppath = ExtractFilePath(".\\X2_Logs\\");
			newpath = apppath + IntToStr(inst) + "\\" + date;
			if (!DirectoryExists(newpath)) {
				ForceDirectories(newpath);
			}
			datetme = FormatDateTime("yyyymmdd-0", Now());
			sprintf(fname, "%s\\%s.txt", newpath, datetme);

			len = str_buf.Length();

			if (FileExists(fname)) {
				log_file = CreateFile(fname,
									  FILE_APPEND_DATA,
									  FILE_SHARE_WRITE,
									  NULL,
									  OPEN_EXISTING, // CREATE_ALWAYS
									  FILE_ATTRIBUTE_NORMAL,
									  NULL);

				if (log_file == INVALID_HANDLE_VALUE) {
//					WriteToMemo("Could not open Log file.");
				}
				else {
					WriteFile(log_file, str_buf.c_str(), len, & written, NULL);
				}
			}
			else {
				log_file = CreateFile(fname,
									  GENERIC_READ | GENERIC_WRITE,
									  0,
									  NULL,
									  CREATE_ALWAYS, // CREATE_ALWAYS
									  FILE_ATTRIBUTE_NORMAL,
									  NULL);

				if(log_file == INVALID_HANDLE_VALUE) {
//					WriteToMemo("Could not open Log file.");
				}
				else {
					WriteFile(log_file, str_buf.c_str(), len, & written, NULL);
				}
			}
			CloseHandle(log_file);
		} catch (Exception & E) {
//			WriteToMemo("Exception WriteLog 2");
		}
}

//---------------------------------------------------------------------------
void Etsi_Decode_Thread( void *lpParam )
{
 	TStringList* DataList = new TStringList;
	try {
		if(FileExists("Directory.txt")) {
			while(true) {
				DataList->LoadFromFile("Directory.txt");
				WriteLog(DataList->Strings[DataList->Count-1]);
//            	DataList->Clear();
//				for(int i = 0; i < DataList->Count; ++i) {
//					Memo1->Lines->Add(DataList->Strings[DataList->Count-1]);
//				}
			}
		}
		else
			WriteLog("Directory.txt not exist.");
	} catch (Exception &e) {
		ShowMessage(e.Message);
		WriteLog("Directory.txt Access Denied.");
	}
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormCreate(TObject *Sender)
{
	for(int i = 1; i <= ParamCount(); i++) {
		if( ParamStr(i).Pos("/inst:") > 0) {
			inst = StrToInt(ParamStr(i).SubString(7,ParamStr(i).Length()));
			break;
		}
	}
	_beginthread(&Etsi_Decode_Thread,0,(void *)inst);

}

//---------------------------------------------------------------------------

