#include <iostream.h>
#include <queue>
int main() {
//	queue<int> q1;
	priority_queue<int> q1;
	int num, value;

	std::cout << "How many numbers you want to insert in queue: ";
	std::cin >> num;

	for(int i = 0; i < num; ++i) {
		std::cout << "Enter " << i+1 << " number: ";
		std::cin >> value;
		q1.push(-value);
	}

	std::cout << "All the value you entered in the queue." << std::endl;
	while(!q1.empty()) {
		std::cout << -q1.top() << " ";
		q1.pop();
	}

	flushall();
	getchar();
	return 0;
}

/*
#include <stack>
int main() {
	stack<int> s1;
	int num, value;

	std::cout << "How many numbers you want to insert in stack: ";
	std::cin >> num;

	for(int i = 0; i < num; ++i) {
		std::cout << "Enter " << i+1 << " number: ";
		std::cin >> value;
		s1.push(value);
	}

	std::cout << "All the value you entered in the stack." << std::endl;
	while(!s1.empty()) {
		std::cout << s1.top() << " ";
		s1.pop();
	}

	flushall();
	getchar();
	return 0;
}


/*
#include <string>
#include <map>
int main() {
	map<int, string> m1;
	map<int, string>::iterator it;
	string name;
	int num_value, rollNo;

	std::cout << "Enter number of student you want to insert." << std::endl;
	std::cin >> num_value;

	for(int i = 0; i < num_value; ++i) {
		std::cout << "Enter " << i+1 << " student rollNo: ";
		std::cin>>rollNo;
		std::cout << std::endl << "Enter " << i+1 << " student name: ";
		std::cin>>name;
		m1.insert(pair<int, string>(rollNo, name));
		std::cout << std::endl;
	}

	std::cout << "Inserted set value: "  << std::endl;
	for(it = m1.begin(); it != m1.end(); ++it)
		std::cout << it->first << " " << it->second << std::endl;
	std::cout << std::endl;

	flushall();
	getchar();
	return 0;
}

/*
#include <set>
int main() {
	multiset<int, greater<int> > s1;
	multiset<int, greater<int> >::iterator it;

	int num_value, value;

	std::cout << "Enter number of value you want to insert." << std::endl;
	std::cin >> num_value;

	for(int i = 0; i < num_value; ++i) {
		std::cin>>value;
		s1.insert(value);
	}

	std::cout << "Inserted set value: "  << std::endl;
	for(it = s1.begin(); it != s1.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;

	set<int> s2(s1.begin(), s1.find(20));
	set<int>::iterator it2;
	for(it2 = s2.begin(); it2 != s2.end(); ++it2)
		std::cout << *it2 << " ";
	std::cout << std::endl;

	flushall();
	getchar();
	return 0;
}

/*
#include <list>
#include <algorithm>
int main() {
	list<int> l1;
	list<int>::iterator it;
	int num_value, value;

	std::cout << "Enter number of value you want to insert." << std::endl;
	std::cin >> num_value;

	for(int i = 0; i < num_value; ++i) {
		std::cin>>value;
		l1.push_back(value);
	}

	it = l1.end();
	advance(it, -1);
	l1.insert(it, 99);

	std::cout << "Inserted list value: "  << std::endl;
	for(it = l1.begin(); it != l1.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;

	flushall();
	getchar();
	return 0;
}
*/
/*
#include <vector>
#include <algorithm>
int main() {
	vector<int> v1, v2;
	vector<int>::iterator it;
	int num_value, value;

	std::cout << "Enter number of value you want to insert." << std::endl;
	std::cin >> num_value;

	for(int i = 0; i < num_value; ++i) {
		std::cin>>value;
		v1.push_back(value);
	}

	std::cout << "Enter number of value you want to insert." << std::endl;
	std::cin >> num_value;

	for(int i = 0; i < num_value; ++i) {
		std::cin>>value;
		v2.push_back(value);
	}

    v1.insert(v1.begin() + 2, 19);

	std::cout << "Inserted vector v1 value: "  << std::endl;
	for(it = v1.begin(); it != v1.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;

	std::cout << "Inserted vector v2 value: "  << std::endl;
	for(it = v2.begin(); it != v2.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;

	it = find(v1.begin(), v1.end(), 19);
    if(it != v1.end())
		v1.erase(it);

	std::cout << "Before vector swaping: "  << std::endl;
	v1.swap(v2);
	for(it = v1.begin(); it != v1.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;

	for(it = v2.begin(); it != v2.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;
    flushall();
	getchar();
	return 0;
}
*/

/*
template<typename I, typename F>
F addition(I num1, F num2) {
	return num1 + num2;
}

template<class I, class F>
class ABC {
	I x;
	F y;
	public :
		ABC(I a, F b) {
			x = a;
			y = b;
		}

		F add() {
			return x + y;
		}


};

int main() {
	ABC<int, float> o1(11, 2.7);
	std::cout << o1.add() << std::endl;
	std::cout << addition<int, float>(10, 3.9);;
	getchar();
	return 0;
}

*/

/*
#include <fstream>
#include <string>

int main() {
	fstream myFile;
	string str;
	char ch;
	myFile.open("file.txt", ios::out | ios::app | ios::in);
	if(myFile == NULL) {
		std::cout << "File not open or created." << std::endl;
	}
	else {
		getline(cin, str);
		myFile << str;
		myFile.seekg(0, ios::beg);
		while(!myFile.eof()) {
			getline(myFile, str);
			std::cout << str;
		}
		myFile.close();
	}
	getchar();
	return 0;
}
*/

/*
Types of inheritance
1. Single inheritance
2. multi level
3. multiple
4. hierarchical
5. hybrid

class A {
	public :
		A() {
			std::cout << "A constructor." << std::endl;
		}

		~A() {
			std::cout << "A destructor." << std::endl;
			getchar();
		}
};

class B : virtual public A {
	public :
		B() {
			std::cout << "B constructor." << std::endl;
		}

		~B() {
			std::cout << "B destructor." << std::endl;
			getchar();
		}
};

class C : virtual public A {
	public :
		C() {
			std::cout << "C constructor." << std::endl;
		}

		~C() {
			std::cout << "C destructor." << std::endl;
			getchar();
		}
};

class D : public B, C {
	public :
		D() {
			std::cout << "D constructor." << std::endl;
		}

		~D() {
			std::cout << "D destructor." << std::endl;
			getchar();
		}
};

int main() {
	D o1;
	getchar();
	return 0;
}

*/
/*
class Shape {
	public :
		virtual void area(int  l, int b) = 0;
		int x;
};

class Rectangle : public Shape{
	public :
		void area(int l, int b) {
			std::cout << "Area of rectangle : " << l*b << std::endl;
		}
};

class Triangle : public Shape{
	public :
		void area(int b, int h) {
			std::cout << "Area of triangle : " << b*h/2 << std::endl;
		}
};

class Object : public Rectangle, Triangle {
	public :
		void area(int l, int b) {
			Rectangle::area(l, b);
			Triangle::area(l, b);
		}
};

int main() {
	Object o1;
	o1.area(2, 3);
	std::cout << "x = " << o1.Rectangle::x << std::endl;
	getchar();
	return 0;
}
*/

/*
class Employee {
	protected :
		char* name;
	public :
		Employee(char* empName);
		Employee(Employee& obj);
		Employee& operator=(Employee& assignName);
		Employee& operator=(const char* str);
		virtual void show();
		virtual ~Employee();
};

Employee::Employee(char* empName = "unknown") {
	name = new char[strlen(empName) + 1];
	strcpy(name, empName);
}

Employee::Employee(Employee& obj) {
	this->name = new char[strlen(obj.name) + 1];
	strcpy(this->name, obj.name);
	std::cout << "Employee copy constructor." << std::endl;
}

Employee& Employee::operator=(Employee& assignName) {
	if(this != &assignName) {
		delete[] this->name;
		this->name = new char[strlen(assignName.name)];
		strcpy(this->name, assignName.name);
	}
	return *this;
}

Employee& Employee::operator=(const char* str) {
	delete[] this->name;
	this->name = new char[strlen(str) + 1];
	strcpy(this->name, str);
	return *this;
}

void Employee::show() {
	std::cout << name << std::endl;
}

Employee::~Employee() {
	std::cout << "Destroying Employee " << this->name << std::endl;
	delete[] name;
	getchar();
}

class Manager : public Employee {
	char* department;
	public :
		Manager(char* name, char* department);
		Manager(Manager& obj);
		Manager& Manager::operator=(Manager& obj);
		void change(char* name, char* department);
		void show();
		~Manager();
};

Manager::Manager(char* name = "Unknown", char* department = "General") : Employee(name) {
	this->department = new char[strlen(department) + 1];
	strcpy(this->department, department);
}

void Manager::show() {
	std::cout << this->name << " " << this->department << std::endl;
}

Manager::Manager(Manager& obj) : Employee(obj) {
	if(this != &obj) {
		delete[] this->department;
		this->department = new char[strlen(obj.department) + 1];
		strcpy(this->department, obj.department);
		std::cout << "Manager copy constructor." << std::endl;
	}
}

Manager& Manager::operator=(Manager& obj) {
	if(this != &obj) {
		Employee::operator=(obj);
		delete[] this->department;
		this->department = new char[strlen(obj.department) + 1];
		strcpy(this->department, obj.department);
	}
	return *this;
}

void Manager::change(char* name, char* department) {
	delete[] this->name;
	this->name = new char[strlen(name) + 1];
	strcpy(this->name, name);
	delete[] this->department;
	this->department = new char[strlen(department) + 1];
	strcpy(this->department, department);
}

Manager::~Manager() {
	std::cout << "Destroying Manager of department " << this->department << std::endl;
	delete[] this->department;
	getchar();
}

int main() {
	Manager m1("Anjani", "Developer");
	Manager m2 = m1;
	m1.change("swapnil", "WebDev");
	m1.show();
	m2.show();
	getchar();
	return 0;
}
*/


/*
class Base {
	protected :
		int x;
};

class Derived : public Base {
	public :
		int y;
		virtual int getX() { x = 0; return  x + 1; }
};

class Derived2 : public Derived {
	public :
		int z;
		int getX() { x = 0; return  x + 2; }
};

int main() {
	Derived2 obj1;
	Derived &obj = obj1;
	std:: cout << obj.getX();
	getchar();
	return 0;
}
*/

/*
// static and dynamic binding
class Base {
	public :
		virtual ~Base() {
			std::cout << "Base destroctor." << std::endl;
			getchar();
		}
};

class Derived : public Base {
	public :

	~Derived() {
		std::cout << "Destructor Derived Class." << std::endl;
		getchar();
	}
};

int main() {
	Base *b1 = new Derived();
	delete b1;
	getchar();
	return 0;
}

*/

/*
class Base {
	int x;
	public :
		int y;
		Base() {}
		Base(int x, int y);
		int getX();
		~Base();
};

Base::Base(int x, int y) {
	this->x = x;
	this->y = y;
	std::cout << "Base class constructor called" << std::endl;
}

int Base::getX() {
	return x;
}

Base::~Base() {
	std::cout << "Base class destructor called" << std::endl;
	getchar();
}

class Derived : public Base {
	public :
		int z;
		void show();
		Derived() {}
		Derived(int x, int y, int z);
		~Derived();
};

Derived::Derived(int x, int y, int z) : Base(x, y) {
	this->z = z;
	std::cout << "Derived class constructor called" << std::endl;
}

void Derived::show() {
	std::cout << "x = " << getX() << std::endl;
	std::cout << "y = " << y << std::endl;
	std::cout << "z = " << z << std::endl;
}
Derived::~Derived() {
	std::cout << "Derived class destructor called" << std::endl;
	getchar();
}
int main() {
	Derived obj(1, 2, 3);
	obj.show();
	Base &b = obj;
	getchar();
	return 0;
}

*/

/*
class myClass {
	static int value;
	int value2;
	public:
		myClass(int value2);
		static void show();

};

myClass::myClass(int value2) {
	myClass::value++;
	this->value2 = value2;
}

void myClass::show() {
	std::cout << "value = " << myClass::value << std::endl;
//	std::cout << "value2 = " << this->value2 << std::endl;
}

int myClass::value;
int main() {
	myClass::show();
	myClass obj(20);
	myClass obj1(15);
	obj.show();
	getchar();
	return 0;
}
*/


/*
class String {
		char* str;
		int size;
	public :
		String(const char* str1);
		String(const String &obj);
		String& operator=(const String &obj);
		~String();
		void print();
};

String::String(const char* str1) {
	this->size = strlen(str1);
	this->str = new char[this->size + 1];
	strcpy(this->str, str1);
}

String::String(const String &obj) {
	this->size = obj.size;
	this->str = new char[this->size + 1];
	strcpy(this->str, obj.str);
}

String& String::operator=(const String &obj) {
	if(this != &obj) {
		delete[] this->str;
		this->size = obj.size;
		this->str = new char[this->size + 1];
		strcpy(this->str, obj.str);
	}
    return *this;
}

String::~String() {
	delete[] this->str;
}

void String::print() {
	std::cout << this->str << std::endl;
}

int main() {
	String s1 = "xyz";
	String s2 = s1;
	s1.print();
	s2.print();
	s1 = "Hello";
	s1.print();
	s2.print();
	getchar();
	return 0;
}

*/

/*
	Number obj1;
	Number obj2 = fun();

class Number {
	int x, y;
	public :
		Number() : x(0), y(0) { //Default constructor
			std::cout << "Default Constructor called." << std::endl;
		};
		Number(int x, int y) {
			this->x = x;
			this->y = y;
		}
		Number(const Number& obj) { //copy constructor
			x = obj.x;
			y = obj.y;
			std::cout << "Copy Constructor called." << std::endl;
		}
};

Number fun() {
	Number obj;
	return obj;
}
 */




/*
#include <string>

string name2;
	char name[25];


	std::cout << "Enter name1: ";
	std::cin.getline(name, 25);
	std::cout << "First name is " << name << std::endl;

	std::cout << "Enter name2: ";
	getline(cin, name2);
	std::cout << "second name is " << name2 << std::endl;
*/

/*
class Time {
	int hours, minutes;
	public :
		Time(int hours, int minutes);
		Time() : hours(0), minutes(0) {}
		Time operator+(Time t);
		friend Time operator+(int hours, Time t);
		friend void operator<<(ostream& out, Time t);
		friend istream& operator>>(istream& in, Time& t);
		void input();
};

Time::Time(int hours, int minutes) {
	this->hours = hours + minutes/60;
	this->minutes = minutes%60;
}

Time Time::operator+(Time t) {
	Time temp;
	temp.hours = this->hours + t.hours + this->minutes/60 + t.minutes/60;
	temp.minutes = this->minutes%60 + t.minutes%60;
	return temp;
}

Time operator+(int hours, Time t) {
	Time temp;
	temp.hours = hours + t.hours;
	temp.minutes = t.minutes;
	return temp;
}

void operator<<(ostream& out, Time t) {
	out << t.hours << " : " << t.minutes << std::endl;
}

istream& operator>>(istream& in, Time &t) {
	std::cout << "Enter hours and  minutes." << std::endl;
	in >> t.hours >> t.minutes;
	return in;
}
*/
