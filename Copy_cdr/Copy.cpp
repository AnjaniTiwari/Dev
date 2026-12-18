//---------------------------------------------------------------------------

#include <vcl.h>
#include <stdio.h>
//#include <process.h>
//#include <windows.h>
#pragma hdrstop

#include "Copy.h"


//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm4 *Form4;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
	: TForm(Owner)
{
}

AnsiString source, temp_folder;


int _fastcall copy_cdr_new(void* parameter) {
    char s_file[500] = {'\0'}, d_file[500] = {'\0'};
	AnsiString rawfile, movfile, rawfile2, movfile2, m_file;
	WIN32_FIND_DATA find_data;
	FILETIME creation_time, current_time;
	ULARGE_INTEGER time;
	AnsiString temp_path = source + "\\*.*";
	unsigned short delay_sec = 2;
	HANDLE file_handle;
	while(true) {
		file_handle = FindFirstFileA(temp_path.c_str(), &find_data);
		if(file_handle != INVALID_HANDLE_VALUE) {
			do {
				if(!(find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
					creation_time = find_data.ftCreationTime;
					time.LowPart = creation_time.dwLowDateTime;
					time.HighPart = creation_time.dwHighDateTime;
					time.QuadPart += delay_sec * 10000000;

					creation_time.dwLowDateTime = time.LowPart;
					creation_time.dwHighDateTime = time.HighPart;
					run:
					GetSystemTimeAsFileTime(&current_time);
					if(CompareFileTime(&current_time, &creation_time) > 0) {
						m_file.sprintf("%s", find_data.cFileName);
						rawfile2 = source + "\\" + find_data.cFileName;
						memset(s_file, 0, strlen(s_file));
						memset(d_file, 0, strlen(d_file));
						sprintf(s_file, "%s", rawfile2);
						movfile2 = temp_folder + "\\" + m_file;
						sprintf(d_file,"%s",movfile2);
						if(MoveFileExA(s_file, d_file, MOVEFILE_REPLACE_EXISTING))
							Form4->Memo1->Lines->Add("File Moved " + movfile2 + " " + IntToStr((int)find_data.nFileSizeLow));
						else
							Form4->Memo1->Lines->Add("Error File Move Failed " + movfile2 + " " + IntToStr((int)find_data.nFileSizeLow));
					}
					else {
						Sleep(delay_sec * 1000);
						goto run;
					}
				}
			}while(FindNextFile(file_handle, &find_data) != 0);
			FindClose(file_handle);
		}
		else
			Form4->Memo1->Lines->Add("Error FindFirstFileA Failed ");
	}
}

int _fastcall copy_cdr(void* parameter) {
	bool isfound, m;
    char rfile[500] = {'\0'}, mfile[500] = {'\0'};
	AnsiString rawfile, movfile, rawfile2, movfile2, m_file;
	TSearchRec sr;
	TDateTime last_modified_time = NULL, current_time = NULL;
	unsigned short file_sleep_s = 2;


	while(true) {
		isfound = FindFirst(source+"\\*" ,faAnyFile-faDirectory, sr) == 0;
		if(isfound)
		{
			last_modified_time = FileDateToDateTime(sr.Time);
			last_modified_time += EncodeTime(0, 0, file_sleep_s, 0);

			do {
                run:
				current_time = Now();
				if(current_time > last_modified_time) {
					m_file =  sr.Name;
					rawfile2 = source + "\\" + sr.Name;
					memset(rfile, 0, strlen(rfile));
					memset(mfile, 0, strlen(mfile));
					sprintf(rfile,"%s",rawfile2);
					movfile2 = temp_folder+"\\" + m_file;
					sprintf(mfile,"%s",movfile2);
					m = MoveFileExA(rfile,mfile,MOVEFILE_REPLACE_EXISTING);
					if(m)
						Form4->Memo1->Lines->Add("File Moved " + movfile2 + " " + IntToStr(sr.Size));
					else
						Form4->Memo1->Lines->Add("Error File Move Failed " + movfile2 + " " + IntToStr(sr.Size));
				}
				else {
					Sleep(file_sleep_s * 1000);
					goto run;
                }

			} while(FindNext(sr) == 0);
			FindClose(sr);
			sr.~TSearchRec();
		}
	}
}
//---------------------------------------------------------------------------
void __fastcall TForm4::FormCreate(TObject *Sender)
{

	bool parameter = false;
	unsigned ThreadId;
	bool type = true;
	uintptr_t copy_cdr_handle = NULL;

	for(int i = 1; i <= ParamCount(); i++) {
		if (ParamStr(i).Pos("/source:") > 0)
			source =  ParamStr(i).SubString(9, ParamStr(i).Length());
		else if (ParamStr(i).Pos("/type") > 0)
			type = false;
	}

	if(source == "")
		Memo1->Lines->Add("source path null.");
	else {
		AnsiString apppath;

		apppath = ExtractFilePath(Application->ExeName);
		temp_folder = apppath + "Temp_CDR";

		if(!DirectoryExists(temp_folder))
			ForceDirectories(temp_folder);

		if(type)
			copy_cdr_handle = BeginThread(NULL, 0, copy_cdr, &parameter, 0, ThreadId);
		else
        	copy_cdr_handle = BeginThread(NULL, 0, copy_cdr_new, &parameter, 0, ThreadId);

		if(copy_cdr_handle == (unsigned int)-1)
			Memo1->Lines->Add("copy cdr thread creation failed.");
		else
			Memo1->Lines->Add("copy cdr thread created successfully.");

	}
}
//---------------------------------------------------------------------------

