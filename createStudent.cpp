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
    Student students[5] = 
    { // 5 students
        {1, "Maelle", 16},
        {2, "Lune", 32},
        {3, "Verso", 28},
        {4, "Monoco", 20},
        {5, "Sciel", 32}
    };

    FILE *file;

    file = fopen("students.db", "wb"); // binary

    for (int i = 0; i < 5; i++) 
    {
        fwrite(&students[i], sizeof(Student), 1, file);
    }

    fclose(file);

    return 0;
}