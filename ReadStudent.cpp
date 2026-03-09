// Name: Madeline Krehely
// Last Modified: 3/9/2026 

#include <iostream>
#include <cstdio>
using namespace std;

struct Student 
{ // id #, name, age
    int id;
    char stuName[30];
    int age;
};

int main() {
    FILE *file;
    Student s;

    file = fopen("students.db", "rb"); // binary

    fseek(file, sizeof(Student) * 2, SEEK_SET); // student 3; multiply by 2 to get to the thing

    fread(&s, sizeof(Student), 1, file); 

    cout << "ID: " << s.id << endl;
    cout << "Name: " << s.stuName << endl;
    cout << "Age: " << s.age << endl;

    fclose(file);

    return 0;
}