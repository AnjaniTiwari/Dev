#include <iostream.h>

//Abstract Class
class Shape {
	public :
		void virtual area(int l, int b) = 0; //pure virtual function
};

class Triangle : public Shape {
	public :
		void area(int l, int b) {
            cout << "Area of triangle : " << l*b;
		}
};

class Square : public Shape {
	public:
		void area(int breadth, int height) {
        	cout << "Area of square : " << breadth*height;
		}
};

int main() {
	Triangle t1;
	Square s2;
	Shape* s1 = &t1;
	s1 = &s2;
//	t1.area(5, 2);
//	s1->area(5, 2);
	s1->area(4, 5);
	getchar();
	return 0;
}
