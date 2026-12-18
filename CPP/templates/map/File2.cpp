#include <iostream.h>
#include <map>
#include <string.h>

int main() {
	map<int, string> m;
	m.insert(pair<int, string>(1, "Anjani Tiwari."));
	m.insert(pair<int, string>(2, "Pawan pandey."));
	m.insert(pair<int, string>(3, "Anil shukla."));

	for(map<int, string>::iterator it = m.begin(); it != m.end(); ++it)
    	std::cout << it->first << " " << it->second << std::endl;
	return 0;
}
