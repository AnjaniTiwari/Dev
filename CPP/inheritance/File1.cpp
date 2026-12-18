#include <iostream.h>

class Person {
	char* name;
	public:
		Person(char* name = NULL) {
			if(name != NULL) {
				int size = strlen(name);
				this->name  = new char[size + 1];
				if(this->name)
					strcpy(this->name, name);
				cout << "details constructor.\n";
			}
			else
            	this->name = NULL;
		}
		Person(const Person& obj) {
			int size = strlen(obj.name);
			this->name  = new char[size + 1];
			if(this->name)
				strcpy(this->name, obj.name);
			cout << "Person copy Destructor.\n";
		}
		virtual ~Person() {
			if(this->name != NULL)
				delete[] name;
			cout << "Details Destructor.\n";
		}
		char* getName() const {
			return name;
		}
		virtual void show() const {
			cout << "fun in base.\n";
		}
		Person& operator=(const Person& obj) {
			if(this != &obj) {
				if(this->name != NULL)
					delete[] this->name;
                int size = strlen(obj.name);
				this->name = new char[size + 1];
				if(this->name)
                	strcpy(this->name, obj.name);
			}
			return *this;
		}
};

class Student : public Person{
	int* id;
	public :
		Student(char* name = NULL, int id = 0) : Person(name){
			this->id = new int;
			if(this->id)
				*(this->id) = id;
			cout << "student constructor.\n";
		}
		Student(const Student& obj) : Person(obj){
			this->id = new int;
			if(this->id)
				*(this->id) = *obj.id;
			cout << "student copy constructor.\n";
		}

		~Student() {
			if(id != NULL)
				delete id;
			cout << "Student Destructor.\n";
		}
		void show() const {
			cout << "name : " << getName() << " " << "id: " << *id <<endl;
		}

		Student& operator=(const Student& obj) {
			if(this != &obj) {
                Person::operator=(obj);
				if(this->id)
					delete this->id;
				this->id = new int;
				if(this->id)
                	*this->id = *obj.id;
			}
			return *this;
		}
};

class temp : public Person {
	int roll;
	public :
		temp(char* name = NULL, int roll = 0) : Person(name) {
			this->roll = roll;
		}
		void show() const{
        	cout << "name : " << getName() << " roll : " << roll << endl;
		}
};

class A {
	int x;
	protected:
		int y;
	public:
		int z;
};

class B : private A {
	public:
//	int getX() { return x; }
	int getY() { return y; }
	int getZ() { return z; }
};

class C : private B {
	public:
//	int getX() { return x; }
	int getY2() { return y; }
	int getZ2() { return z; }
};

int main() {
	C obj1;
	cout << obj1.getY2() << " " <<obj1.getZ2();

	getchar();
	return 0;

}
