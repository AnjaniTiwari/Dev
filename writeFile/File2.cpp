//---------------------------------------------------------------------------

#pragma hdrstop

#include <tchar.h>
#include <iostream.h>
#include <fstream.h>
#include <windows.h>
//---------------------------------------------------------------------------

#pragma argsused
int _tmain(int argc, _TCHAR* argv[])
{

	int x;
	ofstream fout;
	string file = "MaxInitFanout.txt";
	for(int i = 0; i <= 18; ++i) {
		fout.open(file.c_str(), std::ios::out | std::ios::trunc);
		if(fout.is_open()) {
			fout << i;
			Sleep(100);
		}
		else
    		cout << "file open failed." << endl;
		fout.close();
	}

	return 0;
}
//---------------------------------------------------------------------------
