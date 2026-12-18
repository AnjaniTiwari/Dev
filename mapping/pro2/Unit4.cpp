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
	HANDLE conf_data_handle, MapHandle;

	conf_data_handle = OpenFileMapping(	FILE_MAP_ALL_ACCESS,
										FALSE,
										"CONF_DATA");

	if(conf_data_handle == NULL) {
		ShowMessage("OpenFileMapping Failed.");
		return;
	}

	conf_data = (mavconf_data*)MapViewOfFile(conf_data_handle,
											 FILE_MAP_ALL_ACCESS,
											 0,
											 0,
											 sizeof(mavconf_data)* TOTAL_CALLS);

	if(conf_data == NULL) {
		ShowMessage("MapViewOfFile Failed");
		CloseHandle(conf_data_handle);
		return;
	}

	MapHandle = OpenFileMapping(FILE_MAP_ALL_ACCESS, False, "temp");
//	temp1 = MapHandle;
	if(MapHandle == 0)
		ShowMessage("Server not running.");
	else {
		new_x2 = (x2data *) MapViewOfFile(MapHandle,
										  FILE_MAP_ALL_ACCESS,
										  0,
										  0,
										  sizeof(x2data)*300);
		if(new_x2 == NULL) {
//			WriteLog(1000, "MapViewOfFile failed for temp");
			ShowMessage("Server not running.");
		}
		else {
//			init_x2();
			int x;
			x = 1;
		}


	}

	int i;
	for(i = 0; i < TOTAL_CALLS; i++) {
		Memo1->Lines->Add(IntToStr(conf_data[i].status));
  	}

}
//---------------------------------------------------------------------------
