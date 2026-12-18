#include <iostream.h>
AnsiString Decrypt(const AnsiString &Encrypted) {
	AnsiString result = "";
	int i;
	unsigned char ch1,ch2;
	if(UpperCase(Encrypted.SubString(1,3))== "YYY") {
		for(i = 4; i <= Encrypted.Length() ; i++) {
			ch1=(unsigned char)Encrypted[i];
			switch(ch1)
			{
				case 169:
					ch2= 10;
					break;
				case 174:
					ch2= 13;
					break;
//				case 169:
//				case 174:
//					continue;

				case 22:case 23: case 24: case 25:
					ch2 =ch1+10;
					break;

				case 164:
					ch2=36;
					break;
				default:
					if (ch1 >= 27 && ch1 <= 112) {
						ch2=ch1+10;
					}
					else
					{
						ch2=ch1;
					}
					break;
			}
			result += (char)ch2;
		}
	}
	else
	{
		result = Encrypted;
	}
	return result;
}

int main() {

	return 0;
}
