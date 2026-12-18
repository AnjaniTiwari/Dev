#include <iostream.h>
#include <set>

int main() {
	set<int, greater<int> > s1;
	s1.insert(23);
	s1.insert(2);
	s1.insert(21);
	s1.insert(13);
	s1.insert(4);
	s1.insert(1);

	for(set<int, greater<int> >::iterator it = s1.begin(); it != s1.end(); ++it) {
		std::cout << *it << " ";
	}
    std::cout << std::endl;
	set<int> s2(s1.begin(), s1.find(21));

	for(set<int>::iterator it = s2.begin(); it != s2.end(); ++it) {
		std::cout << *it << " ";
	}

	getchar();
	return 0;
}

