//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include <stdio.h>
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
void get_dt(char* date_time, unsigned short dt_size) {
	time_t now = time(0);
	struct tm *ltm = localtime(&now);
	strftime(date_time, dt_size,"%Y%m%d%H%M%S",ltm);
}

 unsigned char* c_alloc(unsigned short size) {
	unsigned char* arr = (unsigned char*)calloc(size+1, sizeof(unsigned char));
	if(arr == NULL) {
		arr;
	}
	return arr;
}

 unsigned short set_len(unsigned char* packet,
			 unsigned short* c_index,
			 unsigned int len) {

	short j = 1;
	unsigned short check = *c_index, count = 0;
	while(len) {
		if(j++ == 1) {
			packet[*c_index] += (unsigned char)len%0x10;
		}
		else {
			packet[*c_index] += (unsigned char)((len%0x10)*0x10);
			j = 1;
			--(*c_index);
			count++;
		}
		len/=0x10;

	}
	if(*c_index == check) {
		--(*c_index);
		count++;
	}
	return count;
}

void char_cpy(unsigned char* dst, unsigned char* src, unsigned short src_len) {
	unsigned short i;
	for(i = 0; i < src_len; i++) {
		dst[i] = src[i];
	}

}

void send_etsiNew(unsigned char* rtp, int r_len, int dir, int pos) {
	unsigned short p_size;
	unsigned char* packet = NULL;
	unsigned short x, len, count;
	unsigned char date_time[20] = {0};
	AnsiString call_id = "";

	if(rtp[0]=='\x45') {
		if(new_x2[pos].etsi_conf_total>0) {

			p_size = r_len + 500;
			packet = c_alloc(p_size);
			x = p_size-1;

			for(int j=0; j<new_x2[pos].etsi_conf_total;j++) {

				//direction
				packet[x--] = (unsigned char)dir;
				packet[x--] = 0x01;
				packet[x--] = 0x82;
				len = 3;

				//rtp
				x-=(r_len-1);
				len+=r_len;
				char_cpy(packet+x, (unsigned char*)rtp, r_len);

				--x;

				len+=set_len(packet, &x, r_len);


				if(r_len < 128) {
					packet[x--] = 0x81;
					len+=1;
				}
				else if(r_len < 255) {
					packet[x--] = 0x81;
					packet[x--] = 0x81;
					len+=2;
				}
				else {
					packet[x--] = 0x82;
					packet[x--] = 0x81;
					len+=2;
				}


				//etsi
				packet[x--] = 0x02;
				packet[x--] = 0x06;
				packet[x--] = 0x05;
				packet[x--] = 0x05;
				packet[x--] = 0x04;
				packet[x--] = 0x80;
                len+=6;

				len+=set_len(packet, &x, len);



				if(len*2 < 256) {
					packet[x--] = 0xAC;
					len+=1;
				}
				else if(len*2 < 510) {
					packet[x--] = 0x81;
					packet[x--] = 0xAC;
					len+=2;
				}
				else {
					packet[x--] = 0x82;
					packet[x--] = 0xAC;
					len+=2;
				}

				len+=set_len(packet, &x, len);

				if(len*2 < 256) {
					packet[x--] = 0xA2;
					len+=1;
				}
				else if(len*2 < 510) {
					packet[x--] = 0x81;
					packet[x--] = 0xA2;
					len+=2;
				}
				else {
					packet[x--] = 0x82;
					packet[x--] = 0xA2;
					len+=2;
				}

				//second direction
				if(dir == 0x00)
					packet[x--] = 0x01;
				else
					packet[x--] = 0x00;

				packet[x--] = 0x01;
				packet[x--] = 0x80;
				len+=3;

				len+=set_len(packet, &x, len);
				if(len*2 < 256) {
					packet[x--] = 0x30;
					len+=1;
				}
				else if(len*2 < 510) {
					packet[x--] = 0x81;
					packet[x--] = 0x30;
					len+=2;
				}
				else {
					packet[x--] = 0x82;
					packet[x--] = 0x30;
					len+=2;
				}


				len+=set_len(packet, &x, len);
				if(len*2 < 256) {
					packet[x--] = 0xA1;
					len+=1;
				}
				else if(len*2 < 510) {
					packet[x--] = 0x81;
					packet[x--] = 0xA1;
					len+=2;
				}
				else {
					packet[x--] = 0x82;
					packet[x--] = 0xA1;
					len+=2;
				}

				len+=set_len(packet, &x, len);
				if(len*2 < 256) {
					packet[x--] = 0xA2;
					len+=1;
				}
				else if(len*2 < 510) {
					packet[x--] = 0x81;
					packet[x--] = 0xA2;
					len+=2;
				}
				else {
					packet[x--] = 0x82;
					packet[x--] = 0xA2;
					len+=2;
				}



				unsigned short s_index, l_index, context1_len = len;
                packet[x--] = 0x02;
				packet[x--] = 0x01;
				packet[x--] = 0x88;
				len+=3;

				//date
				get_dt(date_time, sizeof(date_time));
				s_index = strlen(date_time);
				x -= s_index-1;
				len+=s_index;
				char_cpy(packet+x, date_time, s_index);
				--x;
				len+=set_len(packet, &x, s_index);
				packet[x--] = 0x85;
				len+=1;

				//etsi_to_from count
				l_index = x-1;
				if(dir == 1) {
					count = new_x2[pos].etsi_frmcount;
					new_x2[pos].etsi_frmcount++;
				}
				else {
					count = new_x2[pos].etsi_tocount;
					new_x2[pos].etsi_tocount++;
				}

				//this time set_len use for set count value
				len+=set_len(packet, &x, count);

				l_index = l_index - (x-1);
				len+=set_len(packet, &x, l_index);
				packet[x--] = 0x84;
                len++;


				//callid
				s_index = len;
				call_id.sprintf(new_x2[pos].call_id);
				len+=set_len(packet, &x, StrToInt(call_id));
				x--;
				len+=1;
				len+=set_len(packet, &x, len-s_index);
				packet[x--] = 0x81;
                len++;


				//ip
				packet[x--] = 0x39;
				packet[x--] = 0x39;
				packet[x--] = 0x39;
				packet[x--] = 0x39;
				packet[x--] = 0x04;
				packet[x--] = 0x80;
				len+=6;
				len+=set_len(packet, &x, 6);
				x--;
				packet[x--] = 0x82;
				packet[x--] = 0xA0;
				len+=3;

				len+=set_len(packet, &x, len-s_index);
				x--;
				packet[x--] = 0x82;
				packet[x--] = 0xA3;
				len+=3;


				//target
				s_index = strlen(new_x2[pos].etsi_liid_nos[j]);
				x -= s_index-1;
				len+=s_index;
				char_cpy(packet+x, (unsigned char*)&new_x2[pos].etsi_liid_nos[j], s_index);
				--x;
				len+=set_len(packet, &x, s_index);
				packet[x--] = 0x81;
                len++;

				packet[x--] = 0x0E;
				packet[x--] = 0x01;
				packet[x--] = 0x05;
				packet[x--] = 0x02;
				packet[x--] = 0x02;
				packet[x--] = 0x00;
				packet[x--] = 0x04;
				packet[x--] = 0x07;
				packet[x--] = 0x80;
				len+=9;
				context1_len = len-context1_len;
				len+=set_len(packet, &x, context1_len);
				if(context1_len < 255) {
					x--;
					len++;
				}
				packet[x--] = 0x82;
				packet[x--] = 0xA1;
				len+=2;

                len+=set_len(packet, &x, len);
				if(len*2 < 256) {
					packet[x--] = 0x30;
					len++;
				}
				else if(len*2 < 510) {
					packet[x--] = 0x81;
					packet[x--] = 0x30;
					len+=2;
				}
				else {
					packet[x--] = 0x82;
					packet[x--] = 0x30;
					len+=2;
				}

				WriteFileEtsi(pos, j, packet+x+1, len);
			}//for
			free(packet);
		}//if
	}//\x45
}

//---------------------------------------------------------------------------
void __fastcall TForm4::FormCreate(TObject *Sender)
{
	int len = 0xff;
	unsigned char arr[10] = {0x0100};
	unsigned char tag = (char)len;
	sprintf(arr, "%c", len);
}
//---------------------------------------------------------------------------
