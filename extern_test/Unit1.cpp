//---------------------------------------------------------------------------

#include <vcl.h>
#include <process.h>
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
//---------------------------------------------------------------------------
AnsiString exename, csvfpath2;
CRITICAL_SECTION cs;
char err_msg[1000];

int portnum=1, c_time, fcut, cutf, ttime, c_media, cur_calls=0, max_calls_1hr=0,
	nolog, fn_out, max_ttl_inv=0, ttl_inv = 0, ttl_inv2=0, n_log=0, get_entry_flag=0,
	max_initfan=0, init_cnt = 0, max_initfan_10min = 0;
bool nxt_day = false;

void Decode_Thread( void *lpParam )
{
	while(true) {
		fanout();
		Sleep(1000);
	}

}

void __fastcall TForm1::FormCreate(TObject *Sender)
{
	int i = 0;
	InitializeCriticalSection(&cs);
	_beginthread(&Decode_Thread,0,(void *)i);
}

AnsiString GetDTTM()
{
	unsigned short dd,MM,yy,hh,mm,ss,zzz;
	AnsiString result;
	Now().DecodeDate(&yy,&MM,&dd);
	Now().DecodeTime(&hh,&mm,&ss,&zzz);
	TVarRec v[]={yy,0,MM,0,dd,0,hh,0,mm,0,ss,0,zzz};
	result = Format("%4d%*.2d%*.2d-%*.2d%*.2d%*.2d%*.3d",v,ARRAYSIZE(v)-1);
	return (result);

}

int writecsv_hr(int cnt, int total,int ans_fan_10,int init_fan_10,int max_buf, int maxfan10, int maxfan, int ttl_buff)
{
  	char cfname[200];
	AnsiString date,str,str2,csvfpath;
	HANDLE csv_file; DWORD written1;
	 try{

		  date = FormatDateTime("yyyymmdd",Now());

	 csvfpath=csvfpath2 +"\\"+ date;

		if (!DirectoryExists(csvfpath))
		{
			ForceDirectories(csvfpath);
		}

		str2.sprintf("%s", "Date Time, Calls count, Initiated Fanout, Total Answered Fanout, Total Initiated fanout, In 10min Answerd fanout, In 10min Initiated fanout,Max X2 Calls,Max initiated Fanout,Buffer occupied, Server\n");
	 str="";

	str.sprintf("%s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%s\n",	GetDTTM(),
														cnt,
														maxfan10,
														total,
														fan_total,
														ans_fan_10,
														init_fan_10,
														max_buf,
														maxfan,
														ttl_buff,
														"ABC");

}catch(Exception &E) {
			snprintf(err_msg, sizeof(err_msg), "Exception writecsv_hr1: %s", E.Message.c_str());

	}
		try {
		sprintf(cfname,"%s\\%s-MaxCallStatus-%s.csv",csvfpath,date,"ABC");

	   if(FileExists(cfname)){
			csv_file=CreateFile(cfname,
							FILE_APPEND_DATA,
							FILE_SHARE_WRITE,
							NULL,
							OPEN_EXISTING ,   // CREATE_ALWAYS
							FILE_ATTRIBUTE_NORMAL,
							NULL);
		  if (( csv_file == INVALID_HANDLE_VALUE ))
			 {
//			   WriteLog(1000,"Could not open maxCSV file1.");
			 }else{
			   //	WriteFile(csv_file, str1, 19, &written1, NULL);
			   WriteFile(csv_file, str.c_str(), str.Length(), &written1, NULL);
//			   WriteLog(1000,"Write_csv WriteFile");
			 }
//		   WriteLog(1000,"Write_csv FileExists");
		}else{
		csv_file=CreateFile(cfname,
							GENERIC_READ | GENERIC_WRITE,
							0,
							NULL,
							CREATE_ALWAYS ,   // CREATE_ALWAYS
							FILE_ATTRIBUTE_NORMAL,
							NULL);

			if (( csv_file == INVALID_HANDLE_VALUE ))
			 {
//			   WriteLog(1000,"Could not open maxCSV file.");
			 } else{
			   WriteFile(csv_file, str2.c_str(), str2.Length(), &written1, NULL);
			  // WriteFile(csv_file, str1, 19, &written1, NULL);
			   WriteFile(csv_file, str.c_str(), str.Length(), &written1, NULL);
			 }
			 }
		CloseHandle(csv_file);
	}
	catch(Exception &E) {
			snprintf(err_msg, sizeof(err_msg), "Exception writecsv_hr: %s", E.Message.c_str());
//			WriteLog(1000,err_msg);
	}
//   WriteLog(1000,"End Write_csv");
   return 0;
}

//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
	exename = ExtractFilePath(Application->ExeName);
	csvfpath2 = exename + "Call_Status";
	unsigned long timerslp=10;
int r_resutl=0;
unsigned short hh1,mm1,ss1,nn1,hh,mm,ss,nn;
 try{
// csv_timer=1;
// WriteLog(1000, "T3");


	r_resutl =  writecsv_hr(max_calls_1hr,
							total_calls,
							answerd_call_10min,
							init_fan_calls_10min,
							max_ttl_inv,
							max_initfan_10min,
							max_initfan,
							ttl_inv2);

//	r_resutl=write_ts(max_ts);
//	r_resutl=write_buffer(ttl_inv2);
	EnterCriticalSection(&cs);
	 max_calls_1hr = 0;
	 answerd_call_10min=0;
	 init_fan_calls_10min=0;
	  max_initfan_10min = 0;
	  max_ttl_inv = 0;
//	  csv_timer=2;
		ttl_inv2=0; //////////
//	  max_ts = 0;
//	 chk_csv_timer=Now();
	 LeaveCriticalSection(&cs);
	 // Sleep(timerslp);
//    UpdateCallStatus(connected_calls);  ---
	DecodeTime(Now(),hh,mm,ss,nn);
	if ((hh == 0)&&(!nxt_day)) {
	 EnterCriticalSection(&cs);
	 max_calls_1hr = 0;
	 answerd_call_10min=0;
	 init_fan_calls_10min=0;
	 max_initfan_10min = 0;
	 max_ttl_inv = 0;
	 ttl_inv2 = 0;
	 total_calls=0;
	 max_initfan =0;
	 fan_total = 0;
	 nxt_day = true;
	 LeaveCriticalSection(&cs);
	}
 //DecodeTime(Now(),hh,mm,ss,nn);
	if ((hh == 1)&&(nxt_day)) {
	   nxt_day = false;
	}

//		WriteLog(1000, "T2" );
// UpdateTotalCallStatus(total_calls);    ----
//	   csv_timer=3;
		//Application->ProcessMessages();
	  //csv_timer=4;
	 // WriteLog(1000, "T1" );
	 // csv_timer=5;
	} catch(Exception &E) {
		snprintf(err_msg, sizeof(err_msg), "Exception Timer2Timer: %s", E.Message.c_str());
//		WriteLog(1000,err_msg);
  }
}
//---------------------------------------------------------------------------

