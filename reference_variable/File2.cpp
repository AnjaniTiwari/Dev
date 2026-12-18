#include <iostream>

int main() {
	int num = 10;
	int& ref;
	ref = num;
	int* p = &num;


	std::cout<< &ref << " " << p;
	std::system("pause");
}
