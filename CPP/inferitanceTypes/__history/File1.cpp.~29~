#include <iostream.h>

// multiple inheritance
class Base {
	public :
		int x;
};

class Derived1 {
	public :
		int x;
};

class Derived2 : public Base, public Derived1{
	public :
		int z;
	Derived2(int x1 = 0, int x2 = 0, int z = 0) {
		Base::x = x1;
		Derived1::x = x2;
		this->z = z;
	}
	void show() {
		cout << "x = " << Base::x << " x = " << Derived1::x << " z = " << z << endl;
	}
};
//

//hybrid inheritance

class A {
	public:
		A() {
        	cout << "Class A constructor.\n";
		}
		~A() {
			cout << "Class A destructor.\n";
			getchar();
		}
};

class B : virtual public A{
	public:
		B() {
			cout << "Class B constructor.\n";
		}
		~B() {
			cout << "Class B destructor.\n";
		}
};

class C : virtual public A{
	public:
		C() {
			cout << "Class C constructor.\n";
		}
		~C() {
			cout << "Class C destructor.\n";
		}
};

class D : public B, public C {
	public:
		D() {
			cout << "Class D constructor.\n";
		}

		~D() {
			cout << "Class D destructor.\n";
		}

};

int main() {
	D d1;
	getchar();
	return 0;
}
