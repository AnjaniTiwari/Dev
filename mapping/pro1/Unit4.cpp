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
#define TOTAL_CALLS 300
//---------------------------------------------------------------------------
void __fastcall TForm4::FormCreate(TObject *Sender)
{
  HANDLE conf_data_handle;
  conf_data_handle = CreateFileMapping(INVALID_HANDLE_VALUE,
									   NULL,
									   PAGE_READWRITE,
									   0,
									   sizeof(mavconf_data) * TOTAL_CALLS,
									   "CONF_DATA");
  if(conf_data_handle == NULL) {
	ShowMessage("CreateFileMapping Faild.");
	return;
  }

  conf_data = (mavconf_data*) MapViewOfFile(conf_data_handle,
											FILE_MAP_ALL_ACCESS,
											0,
											0,
											sizeof(mavconf_data) * TOTAL_CALLS);

  if(conf_data == NULL) {
	ShowMessage("MapViewOfFile Faild.");
	CloseHandle(conf_data_handle);
	return;
  }

  int i;
  try {


  for(i = 0; i < TOTAL_CALLS; i++) {
	conf_data[i].status = i;

	Memo1->Lines->Add(IntToStr(conf_data[i].status));
	Memo1->Lines->Add(IntToStr(i));

  }
  } catch (Exception &E) {
	Memo1->Lines->Add(E.Message);
  }
}
//---------------------------------------------------------------------------
