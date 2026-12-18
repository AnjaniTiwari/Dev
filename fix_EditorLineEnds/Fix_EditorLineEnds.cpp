//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Fix_EditorLineEnds.h"
#include <stdio.h>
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
unsigned short i;
short s_index;
AnsiString source = "";
bool run = true;
//---------------------------------------------------------------------------
void ttr_thread(void* data) {
	char s_file[250] = {'\0'}, d_file[250] = {'\0'};
	AnsiString rawfile, movfile, rawfile2, movfile2, m_file;
	WIN32_FIND_DATA find_data;
	unsigned ttr_count = 0, count;
	HANDLE file_handle;

	if(source != "") {
		AnsiString dst = source + "\\old_ttr_files\\";
		AnsiString temp_path;

		sprintf(d_file, "%s", dst.c_str());
		if(!DirectoryExists(dst)) {
			CreateDirectoryA(d_file, NULL);
		}
		else {
			temp_path = dst + "\\*.ttr";
			file_handle = FindFirstFileA(temp_path.c_str(), &find_data);
			if(file_handle != INVALID_HANDLE_VALUE) {
            	rawfile2 = "";
				do {
					if(!(find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
						m_file.sprintf("%s", find_data.cFileName);
						if(rawfile2 == "")
							rawfile2 = m_file;
						else if(rawfile2 == m_file)
                        	break;
						AnsiString val = m_file.SubString(1, m_file.Pos("Editor")-1);
						if(val != "") {
							count = StrToInt(val);
							if(ttr_count <= count) {
								ttr_count = count;
								ttr_count++;
							}
						}
					}
				}while(FindNextFile(file_handle, &find_data) != 0);
				FindClose(file_handle);
			}
        }

        temp_path = source + "\\*.ttr";

		while(run) {
			file_handle = FindFirstFileA(temp_path.c_str(), &find_data);
			if(file_handle != INVALID_HANDLE_VALUE) {
				do {
					if(!(find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
						m_file.sprintf("%s", find_data.cFileName);
						rawfile2 = source + "\\" + find_data.cFileName;
						memset(s_file, 0, strlen(s_file));
						memset(d_file, 0, strlen(d_file));
						sprintf(s_file, "%s", rawfile2);
						movfile2 = dst + IntToStr((int)ttr_count) + m_file;
						sprintf(d_file,"%s",movfile2);
						if(MoveFileExA(s_file, d_file, MOVEFILE_REPLACE_EXISTING))
							Form1->Memo1->Lines->Add("File Moved " + movfile2);
						else
							Form1->Memo1->Lines->Add("Error File Move Failed " + movfile2);
						ttr_count++;
					}
				}while(FindNextFile(file_handle, &find_data) != 0);
				FindClose(file_handle);
			}
//			else
//				Form1->Memo1->Lines->Add("Error FindFirstFileA Failed.");
			Sleep(1000);
		}
		Form1->Memo1->Lines->Add("ttr_thread exit.");
	}
	else {
		Form1->Memo1->Lines->Add("/source: Invalid parameter!");
		ShowMessage("/source: Invalid parameter!");
	}
}

//---------------------------------------------------------------------------
void __fastcall TForm1::FormCreate(TObject *Sender)
{
	for(i = 1; i <= ParamCount(); i++) {
		if((s_index = ParamStr(i).Pos("/source:")) >= 0) {
			source = ParamStr(i).SubString(s_index+8, (ParamStr(i).Length()-s_index));
			Memo1->Lines->Add("source path:" + source);
		}
	}

	_beginthread(ttr_thread, 0, NULL);


}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormClose(TObject *Sender, TCloseAction &Action)
{
	run = false;
}
//---------------------------------------------------------------------------
