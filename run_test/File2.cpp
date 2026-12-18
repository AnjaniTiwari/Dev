#include <iostream>


struct node {
	char str[10];
	int x;
};



int main() {
	node n1;
	strcpy(n1.str, "Hello");
	for(char ch : n1.str) {
		std::cout << ch;
	}
}
