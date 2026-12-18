#include <iostream.h>

class test {
	public:
		static int x;
		int y;
		static void show();
};

void test::show() {
	cout << "x = " << x << endl;
}

int test::x = 10;         // initialized compalsory
int main() {
	test::show();
	getchar();
	return 0;
}
