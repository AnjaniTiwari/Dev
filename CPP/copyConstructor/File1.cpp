#include <iostream.h>

class String {
	char* str;
	public :
		String(const char* str = NULL);
		String(const String &obj);
		~String();
		void change(const char* newStr);
		friend void operator<<(ostream &cout, const String &obj);
		String& operator=(const String &obj);
};

String& String::operator=(const String &obj) {
	if(this != &obj && obj.str) {
		if(this->str)
			delete[] this->str;
		unsigned int size = strlen(obj.str);
		this->str = new char[size + 1];
		if(this->str) {
			strcpy(this->str, obj.str);
			return *this;
		}
	}
	return *this;
}

void operator<<(ostream &cout, const String &obj) {
	cout << obj.str << endl;
}

String::String(const String &obj) {
	if(obj.str) {
		unsigned int size = strlen(obj.str);
		this->str = new char[size + 1];
		if(this->str)
			strcpy(this->str, obj.str);
	}
}



String::String(const char* str) {
	if(str) {
		unsigned int size = strlen(str);
		this->str = new char[size + 1];
		if(this->str)
			strcpy(this->str, str);
	}
	else
    	this->str = NULL;
}

String::~String() {
	if(this->str) {
		delete[] this->str;
		this->str = NULL;
	}
}

void String::change(const char* newStr) {
	if(newStr) {
		unsigned int newSize = strlen(newStr);
		if(this->str)
			delete[] this->str;
		this->str = new char[newSize + 1];
		strcpy(this->str, newStr);
	}
}

int main() {
	String obj1("Anjani Tiwari");
	String obj2, obj3;
	obj3 = obj2 = obj1;
	obj1.change("Amit Shukla");
    cout << obj1;
	cout << obj2;
	obj3 = obj3;
	cout << obj3;
	getchar();
	return 0;
}
