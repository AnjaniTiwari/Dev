//---------------------------------------------------------------------------

#pragma hdrstop
#include <iostream.h>
#include <tchar.h>
//---------------------------------------------------------------------------

#pragma argsused
int _tmain(int argc, _TCHAR* argv[])
{
	if(1) {
		std::cout << "if condition." << std::endl;
	}
	else {
		GO:
		std::cout << "if condition." << std::endl;
	}

	int n = 1;
//    GO:
	try
	{
	while(n++ < 10) {

	}
	}
	catch(exception &e) {

	}
	goto GO;
	return 0;
}
//---------------------------------------------------------------------------
