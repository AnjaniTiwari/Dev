#include <iostream.h>

class Time {
	int hours, minutes;
	public:
		Time(int hours, int minutes);
		Time operator+(Time t);
		Time operator+(int hours);
		Time operator-(Time t);
		friend Time operator+(int hours, Time t1);
		inline void display();
		friend void operator<<(ostream &cout, Time t1);
		friend void operator>>(istream &cin, Time &t1);
};

Time::Time(int hours = 0, int minutes = 0) {
	this->hours = hours;
	this->minutes = minutes;
}

Time Time::operator+(Time t) {
	Time t2;
	t2.minutes = (this->minutes + t.minutes)%60;
	t2.hours = this->hours + t.hours + (this->minutes + t.minutes)/60;
	return t2;
}

Time Time::operator+(int hours) {
	Time t;
	t.hours = this->hours + hours;
	t.minutes = this->minutes;
	return t;
}

Time Time::operator-(Time t) {
	Time t2;
	t2.minutes = (this->minutes - t.minutes)%60;
	t2.hours = this->hours - t.hours + (this->minutes - t.minutes)/60;
	return t2;
}

void Time::display() {
	cout << hours << " : " << minutes << std::endl;
}

Time operator+(int hours, Time t1) {
	Time t;
	t.hours = hours + t1.hours;
	t.minutes = t1.minutes;
	return t;
}
void operator<<(ostream &cout, Time t1) {
	cout << t1.hours << " : " << t1.minutes << std::endl;
}

void operator>>(istream &cin, Time &t1) {
	cout << "Enter hours: ";
	cin >> t1.hours;
	cout << "Enter minutes: ";
	cin >> t1.minutes;
}

int main() {
	Time t1;
	cin >> t1;
	cout << t1;
    system("pause");
	return 0;
}
