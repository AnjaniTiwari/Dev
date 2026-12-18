#include <iostream.h>
#include <vector>
#include <limits>

vector<int> fillData(void) {
	vector<int> v;
	int value;
	for(int i = 0; i < 5; ++i) {
		std::cout << "Enter " << i+1 << " value: ";
		std::cin >> value;
		v.push_back(value);
		std::cout<<std::endl;
	}
	return v;
}
int main() {
	vector<int> v = fillData();
	for(vector<int>::iterator it = v.begin(); it != v.end(); ++it) {
    	cout << *it << " ";
	}
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	v.clear();
	getchar();
	return 0;
}
