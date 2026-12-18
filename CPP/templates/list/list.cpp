#include <iostream.h>
#include <list>
#include <limits>
#include <String>

int main() {
	list<string> name_list;
	int count;
	string name;
	list<string>::iterator it;

	std::cout << "Enter number of names: ";
	std::cin >> count;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	for(int i = 0; i < count; ++i) {
		getline(cin, name);
		name_list.push_back(name);
	}
    it = name_list.begin();
	advance(it, 2);
	name_list.erase(it);

    name_list.remove("qqqqqqq");
	std::cout << std::endl << "name list." << std::endl;
	for(it = name_list.begin(); it != name_list.end(); ++it) {
    	std::cout << *it << std::endl;
	}
	getchar();
	return 0;
}

