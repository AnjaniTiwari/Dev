#include <iostream>
#include <conio.h>
using namespace std;


template <typename X>
X add(X n1, X n2) {
	return n1 + n2;
}

int main() {
	std::cout << add(1, 3) << std::endl;
	std::cout << add(1.5, 3.1) << std::endl;
	getch();
}
