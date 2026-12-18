#include <iostream.h>
#include "File2.cpp"

//using namespace mySpace;
int main() {
	mySpace::x = 100;
	std::cout << mySpace::add(5) << std::endl;
	getchar();
	return 0;
}
