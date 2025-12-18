#include <stdio.h>
#include <string.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

void printHeader();
void printStudent(struct Student s);
void printFooter();
void inputStudent(struct Student* s);
void inputAndDisplayStudents();
void saveToFile(struct Student* students, int n);
void readFromFileAndDisplay();


// Hàm in tiêu đề bảng
void printHeader() {
    printf("\n");
    printf("+------+----------------------+------+------+\n");
    printf("|  ID  |        Name          | Age  | GPA  |\n");
    printf("+------+----------------------+------+------+\n");
}

// Hàm in một dòng dữ liệu
void printStudent(struct Student s) {
    printf("| %4d | %-20s | %4d | %4.2f |\n", s.id, s.name, s.age, s.gpa);
}

// Hàm in chân bảng
void printFooter() {
    printf("+------+----------------------+------+------+\n");
}

int main() {
    // Khởi tạo 3 sinh viên
    struct Student students[3];
    
    // Sinh viên 1
    students[0].id = 1;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.75;
    
    // Sinh viên 2
    students[1].id = 2;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 21;
    students[1].gpa = 3.90;
    
    // Sinh viên 3
    students[2].id = 3;
    strcpy(students[2].name, "Le Van C");
    students[2].age = 19;
    students[2].gpa = 3.65;
    
    // In tiêu đề
    printf("DANH SACH SINH VIEN");
    printHeader();
    
    // In danh sách sinh viên
    for (int i = 0; i < 3; i++) {
        printStudent(students[i]);
    }
    
    // In chân bảng
    printFooter();
    saveToFile(students, 3);
    inputAndDisplayStudents();
    return 0;
}
