//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
	TMemo *Memo1;
	void __fastcall FormCreate(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
};
struct x2data
{
	int 			status;
	char			corln_id[50];
	char			call_id[50];
	char      		cal_dir[50];
	char	 	  	liid[50];
	char	 		date_tme[50];
	char			targetnum[50];
	char			imsi[50];
	char            litid[20];
	int				data_index;
	bool			got_new;
	unsigned long   handle[50];
	char			othernum[100];
	int 			conf_total;
	char 			conf_nos[25][50];
	unsigned short 	fp1[50];
	int 			c_first;
	int 			call_cin;
	int 			videocall;
	char			cli_num[50];
	char 			out_ip[100];
	int 			amr,amrwb,amr2,amrwb2,dtmf1,dtmf2,dtmf3,pcmu,pcma,opus,evs,evs2;
	bool			amr_octete,amrwb_octete,amr_octete2,amrwb_octete2,imei_flag,gotX3,ontimer;
	//test
	TDateTime 		startTm, invitetm;
	//
	int				x2count,x3count;
	int 			etsi_conf_total;
	char 			etsi_conf_nos[10][50];
	char 			etsi_liid_nos[10][50];
	int 			etsi_frmcount,etsi_tocount;
	char 			date[20];
	char			time[20];
};
x2data *new_x2;

//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
