//---------------------------------------------------------------------------

#ifndef Unit4H
#define Unit4H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
//---------------------------------------------------------------------------
class TForm4 : public TForm
{
__published:	// IDE-managed Components
	TMemo *Memo1;
	void __fastcall FormCreate(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm4(TComponent* Owner);
};
//---------------------------------------------------------------------------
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
	unsigned long   handle[35];
	char			othernum[100];
	int 			conf_total;
	char 			conf_nos[35][50];
	unsigned short 	fp1[50];
	int 			c_first;
	int 			call_cin;
	int 			videocall;
	char			cli_num[50];
	char 			out_ip[100];
	int 			amr,amrwb,amr2,amrwb2,dtmf1,dtmf2,dtmf3,pcmu,pcma,opus,evs,evs2;
	bool			amr_octete,amrwb_octete,amr_octete2,amrwb_octete2,imei_flag,gotX3,ontimer;
	//test
	TDateTime 		startTm, invitetm, byetm;
	//
	int				x2count,x3count;
	int 			etsi_conf_total;
	char 			etsi_conf_nos[35][50];
	char 			etsi_liid_nos[35][50];
	int 			etsi_frmcount,etsi_tocount;
	char 			date[20];
	char			time[20];
};
x2data *new_x2;

struct mavconf_data
{
 char	   corr_id[50];
 char    call_id[500];
 char	   litid[50];
 bool	   bye_flag;
 int 	   status;
};
mavconf_data *conf_data;
extern PACKAGE TForm4 *Form4;
//---------------------------------------------------------------------------
#endif
