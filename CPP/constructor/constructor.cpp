#include <iostream.h>

class Demo {
	int m_value1, m_value2;
	public:
		Demo(int value1 = 0, int value2 = 0) {
			m_value1 = value1;
			m_value2 = value2;
		}
		int getValue1() const { return m_value1; }
		int getValue2() const { return m_value2; }
		void setValue1(int value1) { m_value1 = value1; }
};

int main() {
	const Demo obj;
    obj.setValue1(50);
	std::cout << obj.getValue1() << " " << obj.getValue2() << std::endl;
	getchar();
	return 0;
}
