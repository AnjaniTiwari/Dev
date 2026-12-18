//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "cap_multi_interface.h"
#include "pcap.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm4 *Form4;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
pcap_t* adhandle[MAX_INTERFACE];
pcap_if_t *alldevs, *d;
pcap_t *fp;
char errbuf[PCAP_ERRBUF_SIZE];
char fltr[100];
unsigned int inter, pkt_cnt;
u_int netmask;
HANDLE hudpThread;
DWORD dwThreadId2;
AnsiString interface_name[MAX_INTERFACE]  = {{"NPF_{E9DB9FFB-9DE9-45AA-A3CC-398E97BAB089}"}, {"NPF_{4AE6B55C-6DD6-427D-A5BB-13535D4BE926}"}};
bool cap_flag = true;
int udp_port2 = 6666;
struct bpf_program fcode;
//---------------------------------------------------------------------------

void WriteToMemo(AnsiString str) {
	Form4->Memo1->Lines->Add(str);
}

//---------------------------------------------------------------------------
DWORD WINAPI getCapturesThread( LPVOID lpParam ) {
char str[1000];
//sprintf(str,"\nListening on %d  %s...\n",interface_number,d->description);
//sprintf(str, "\nListening on %s...\n", interface_name);
//WriteToMemo(str);
//WriteLog(1000,str);
int paclen,protocol_type=0;
AnsiString s_ip;
int pr_port=0;
unsigned char strData[3000];
AnsiString  ip="",s_prt2="";
/* At this point, we don't need any more the device list. Free it */
pcap_freealldevs(alldevs);
time_t local_tv_sec;
struct pcap_pkthdr *header;
const u_char *pkt_data;
int res = 0;
/* Retrieve the packets */

	for(int i_count = 0; i_count < MAX_INTERFACE; i_count++) {
		while (((res = pcap_next_ex( adhandle[i_count], &header, &pkt_data)) >= 0)&&cap_flag){
	//		try{
			if (res == 0)
				/* Timeout elapsed */
			   { //Form1->udpchk->Enabled=true;
				continue;
			   }
			  //Form1->udpchk->Enabled=false;
	//		strftime( timestr, sizeof timestr, "%H:%M:%S", &ltime);
	//		sprintf(str,"%s,%.6d len:%d\n", timestr, header->ts.tv_usec, header->len);
			sprintf(str,"i_count[%d] :packet\n", i_count);
			WriteToMemo(str);

			/* Print the packet */

			protocol_type=pkt_data[23];
			if (protocol_type==01) {
			 paclen=header->caplen-70;
				memset(strData,0,sizeof strData);
			 memcpy(&strData[0],&pkt_data[14],28);
			 memcpy(&strData[28],&pkt_data[70],paclen);
		try{
			if (pkt_cnt == 1000000) {
			  pkt_cnt=1;
			}
			pkt_cnt = pkt_cnt+1;
		   ip.sprintf("%d.%d.%d.%d",pkt_data[26],pkt_data[27],pkt_data[28],pkt_data[29]);
			s_prt2.sprintf("%02.2X%02.2X",pkt_data[34],pkt_data[35]);
	//		pr_port=Hex2Decimal(s_prt2);

			}catch(Exception &E) {
	//		snprintf(err_msg, sizeof(err_msg), "Exception udpProcessA: %s", E.Message.c_str());
	//		WriteLog(1000,err_msg);
	  }

	//	  try{
	//  for (int i=0; i < max_call; i++)
	//	{
	//	 if(((pr_port == ALUnew_x2[i].to_port)&& (ip == ALUnew_x2[i].to_ip))||
	//		((pr_port == ALUnew_x2[i].frm_port)&&(ip == ALUnew_x2[i].frm_ip))||
	//		((pr_port == ALUnew_x2[i].vto_port)&&(ip == ALUnew_x2[i].vto_ip))||
	//		((pr_port == ALUnew_x2[i].vfrm_port)&&(ip == ALUnew_x2[i].vfrm_ip)))
	//		{
	//		// temp=i;
	//		X3startTm=Now();
	//		 r_x3[i].x3_data[r_x3[i].raw_write].len = paclen;
	////		 r_x3[i].x3_data[r_x3[i].raw_write].cms_len = paclen+28; /////////////
	//		 r_x3[i].x3_data[r_x3[i].raw_write].prt = pr_port;
	//		 sprintf(r_x3[i].x3_data[r_x3[i].raw_write].peer_ip,"%s",ip);
	//		memcpy(&r_x3[i].x3_data[r_x3[i].raw_write].buffer[0],&pkt_data[70],paclen);
	////		memcpy(&r_x3[i].x3_data[r_x3[i].raw_write].cms_buffer[0],&strData[0],paclen+28);  /////////
	//		r_x3[i].raw_write++;
	//		if (r_x3[i].raw_write == max_p) {
	//			r_x3[i].raw_write = 0;
	//		}
	//		 r_x3[i].total_write++;
	//
	//		 break;
	//		}//	//////////if correlation id and litid
	//	   }/////////////for
	//}catch(Exception &E) {
	//		snprintf(err_msg, sizeof(err_msg), "Exception udpProcess: %s", E.Message.c_str());
	//		WriteLog(1000,err_msg);
	//  }
	//
	////		 udpProcess(paclen);
	//		}else {
	//		//memcpy(&strData[0],&pkt_data[42],header->caplen-42);
	//		paclen=header->caplen-42;
	//try{
	//		if (pkt_cnt == 1000000) {
	//		  pkt_cnt=1;
	//		}
	//		pkt_cnt = pkt_cnt+1;
	//	   ip.sprintf("%d.%d.%d.%d",pkt_data[26],pkt_data[27],pkt_data[28],pkt_data[29]);
	//		s_prt2.sprintf("%02.2X%02.2X",pkt_data[34],pkt_data[35]);
	//		pr_port=Hex2Decimal(s_prt2);
	//
	//		}catch(Exception &E) {
	//		snprintf(err_msg, sizeof(err_msg), "Exception udpProcessA: %s", E.Message.c_str());
	//		WriteLog(1000,err_msg);
	//  }
	//
	//	  try{
	//		for (int i=0; i < max_call; i++)
	//	{
	//	 if(((pr_port == ALUnew_x2[i].to_port)&& (ip == ALUnew_x2[i].to_ip))||
	//		((pr_port == ALUnew_x2[i].frm_port)&&(ip == ALUnew_x2[i].frm_ip))||
	//		((pr_port == ALUnew_x2[i].vto_port)&&(ip == ALUnew_x2[i].vto_ip))||
	//		((pr_port == ALUnew_x2[i].vfrm_port)&&(ip == ALUnew_x2[i].vfrm_ip)))
	//		{
	//		// temp=i;
	//		X3startTm=Now();
	//		 r_x3[i].x3_data[r_x3[i].raw_write].len = paclen;
	////		 r_x3[i].x3_data[r_x3[i].raw_write].cms_len = header->caplen-14;
	//		 r_x3[i].x3_data[r_x3[i].raw_write].prt = pr_port;
	//		 sprintf(r_x3[i].x3_data[r_x3[i].raw_write].peer_ip,"%s",ip);
	//		memcpy(&r_x3[i].x3_data[r_x3[i].raw_write].buffer[0],&pkt_data[42],paclen);
	////		memcpy(&r_x3[i].x3_data[r_x3[i].raw_write].cms_buffer[0],&pkt_data[14],header->caplen-14);
	//		r_x3[i].raw_write++;
	//		if (r_x3[i].raw_write == max_p) {
	//			r_x3[i].raw_write = 0;
	//		}
	//		 r_x3[i].total_write++;
	//
	//		 break;
	//		}//	//////////if correlation id and litid
	//	   }/////////////for
	//}catch(Exception &E) {
	//		snprintf(err_msg, sizeof(err_msg), "Exception udpProcess: %s", E.Message.c_str());
	//		WriteLog(1000,err_msg);
	//  }
	//
	//
	//		//udpProcess(paclen);
	//		}
	//		}catch(Exception &E) {
	//			snprintf(err_msg, sizeof(err_msg), "Exception getCapturesThread: %s", E.Message.c_str());
	//			WriteLog(1000,err_msg);
		 }
		}
	}
	return 0;
}
//---------------------------------------------------------------------------
void interfaceFilter(){
char str[500];
	try{
		if (pcap_findalldevs_ex(PCAP_SRC_IF_STRING, NULL, &alldevs, errbuf) == -1) {
			fprintf(stderr,"Error in pcap_findalldevs_ex: %s\n", errbuf);
		}

		for(d=alldevs; d; d=d->next) {
			sprintf(str,"%d. %s\n    ", ++inter, d->name);
			WriteToMemo(str);
			if (d->description) {
//				sprintf(str," (%s)\n", d->description);
//				WriteToMemo(str);
			}
			else{
				sprintf(str," (No description available)\n");
				WriteToMemo(str);
			}
		}
	}catch(Exception &E) {
		//		snprintf(err_msg, sizeof(err_msg), "Exception interfaceFilter1: %s", E.Message.c_str());
		//		WriteLog(1000,err_msg);
	}

//	try{
		AnsiString iname = "";
		int index = 0;
		if(*interface_name == "")
				return;
		for(int i_count = 0; i_count < MAX_INTERFACE; i_count++) {
			d = alldevs;
			do {
				iname.sprintf("%s", d->name);
				index = iname.Pos("Device\\") + 6;
				iname.Delete(1, index);
				if(iname == interface_name[i_count])
					break;
				else
					d = d->next;
			}while(d);

			if(d != NULL)
				sprintf(str, "Selected Interface: %s", iname);
			else {
				sprintf(str, "Invalid Interface: %s", interface_name[i_count]);
				WriteToMemo(str);
				return;
			}
			WriteToMemo(str);			if ( (adhandle[i_count] = pcap_open_live(d->name, 65536, PCAP_OPENFLAG_PROMISCUOUS, 1000, errbuf) ) == NULL) {
				fprintf(stderr,"\nUnable to open the adapter. %s is not supported by WinPcap\n", d->name);
				pcap_freealldevs(&alldevs[i_count]);
			}

			if (d->addresses != NULL)
				netmask=((struct sockaddr_in *)(d->addresses->netmask))->sin_addr.S_un.S_addr;
			else
				netmask=0xffffff;
//		}catch(Exception &E) {
			//		snprintf(err_msg, sizeof(err_msg), "Exception interfaceFilter2: %s", E.Message.c_str());
			//		WriteLog(1000,err_msg);
//  		}

			//compile the filter
			//try{
			sprintf(fltr,"udp dst port %d",udp_port2);
			WriteToMemo(fltr);
			if (pcap_compile(adhandle[i_count], &fcode,fltr , 1, netmask) < 0) {
				sprintf(str,"\nUnable to compile the packet filter. Check the syntax.\n");
				//		WriteLog(1000,str);
				pcap_freealldevs(&alldevs[i_count]);
				//        return -1;
			}
			//set the filter
			if (pcap_setfilter(adhandle[i_count], &fcode) < 0) {
				sprintf(str,"\nError setting the filter.\n");
			//		WriteLog(1000,str);
				pcap_freealldevs(&alldevs[i_count]);
			}
			//  }catch(Exception &E) {
			//		snprintf(err_msg, sizeof(err_msg), "Exception interfaceFilter3: %s", E.Message.c_str());
			//		WriteLog(1000,err_msg);
			//  }
		}
		try{
			//cap_flag = true;
			hudpThread = CreateThread(
									NULL,           // default security attribute
									0,              // use default stack size
									getCapturesThread,	// thread function
									0,              // argument to thread function
									0,              // use default creation flags
									&dwThreadId2);   // returns the thread identifier
			}catch(Exception &E) {
			//		snprintf(err_msg, sizeof(err_msg), "Exception interfaceFilter4: %s", E.Message.c_str());
			//		WriteLog(1000,err_msg);
			}
}


void __fastcall TForm4::FormCreate(TObject *Sender)
{
	interfaceFilter();
}
//---------------------------------------------------------------------------
