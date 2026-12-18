#include <iostream.h>
#include <fstream>

class student {
	public :
	int rollno;
	char name[20];
	student(int rollno = 0, char* name = "");
};

student::student(int rollno, char* name) {
	this->rollno = rollno;
	strcpy(this->name, name);
}

int main() {
	student s;
	int exit;

	fstream file("student.dat", ios::out | ios::binary);
	if(!file.fail()) {
		do {
			cout << "Enter rollNo: ";
			cin >> s.rollno;
			cin.ignore();
			cout << "\nEnter name: ";
			cin.getline(s.name, sizeof(s.name));
			file.write((char*)&s, sizeof(student));
			cout << "exit press -1 : ";
			cin >> exit;
		} while(exit != -1);
		file.close();
	}

	file.open("student.dat", ios::in | ios::out | ios::binary);
	if(!file.fail()) {
		while(file.read((char*)&s, sizeof(student))) {
			if(s.rollno == 2) {
				cout << "Enter rollNo: ";
				cin >> s.rollno;
				cin.ignore();
				cout << "\nEnter name: ";
				cin.getline(s.name, sizeof(s.name));
				file.seekp(-sizeof(student), ios::cur);
				file.write((char*)&s, sizeof(student));
				break;
			}
		}
//		file.clear();
		file.seekg(0, ios::beg);
//		int pos = file.tellg();
		while(file.read((char*)&s, sizeof(student)))
			cout << s.rollno << " " << s.name << endl;

		file.close();
	}
	getchar();
	return 0;
}
