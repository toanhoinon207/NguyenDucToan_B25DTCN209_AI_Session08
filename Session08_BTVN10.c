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
// Hàm nhập thông tin 1 sinh viên từ bàn phím
void inputStudent(struct Student* s) {
    printf("Nhap ID: ");
    scanf("%d", &(s->id));
    getchar(); // Đọc bỏ ký tự '\n' dư thừa
    printf("Nhap ten: ");
    fgets(s->name, sizeof(s->name), stdin);
    size_t len = strlen(s->name);
    if(len > 0 && s->name[len-1] == '\n') s->name[len-1] = '\0';
    printf("Nhap tuoi: ");
    scanf("%d", &(s->age));
    printf("Nhap GPA: ");
    scanf("%f", &(s->gpa));
    getchar(); // Đọc bỏ ký tự '\n' dư thừa
}

void inputAndDisplayStudents() {
    struct Student students[5];
    int n;
    printf("Nhap so luong sinh vien (toi da 5): ");
    scanf("%d", &n);
    while(n < 1 || n > 5) {
        printf("So sinh vien phai tu 1 den 5. Nhap lai: ");
        scanf("%d", &n);
    }
    getchar(); // Đọc bỏ ký tự '\n' dư thừa

    for(int i = 0; i < n; i++) {
        printf("\nNhap thong tin sinh vien thu %d:\n", i+1);
        inputStudent(&students[i]);
    }

    printf("\nDANH SACH SINH VIEN NHAP TU BAN PHIM\n");
    printHeader();
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
    printFooter();
    saveToFile(students, n);
    readFromFileAndDisplay();
}
void saveToFile(struct Student* students, int n) {
    FILE *fp = fopen("students.txt", "w");
    if (fp == NULL) {
        printf("Khong the mo file students.txt de ghi!\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d,%s,%d,%.2f\n", 
            students[i].id, 
            students[i].name, 
            students[i].age, 
            students[i].gpa
        );
    }
    fclose(fp);
    printf("Da luu danh sach sinh vien vao students.txt\n");
}
void readFromFileAndDisplay() {
    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("Khong the mo file students.txt de doc!\n");
        return;
    }
    
    struct Student students[100];
    int n = 0;
    while (fscanf(fp, "%d,%49[^,],%d,%f\n", 
                  &students[n].id, 
                  students[n].name, 
                  &students[n].age, 
                  &students[n].gpa) == 4) {
        n++;
        if (n >= 100) {
            printf("Da dat toi han muc 100 sinh vien.\n");
            break;
        }
    }
    fclose(fp);

    if (n == 0) {
        printf("Khong co du lieu de hien thi!\n");
        return;
    }

    printf("\nDANH SACH SINH VIEN DOC TU FILE\n");
    printHeader();
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
    printFooter();
}
void readStudentsFromFileAndPrint() {
    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("Khong the mo file students.txt de doc!\n");
        return;
    }

    struct Student students[100];
    int n = 0;
    while (fscanf(fp, "%d,%49[^,],%d,%f\n",
                  &students[n].id,
                  students[n].name,
                  &students[n].age,
                  &students[n].gpa) == 4) {
        n++;
        if (n >= 100) {
            printf("Da dat toi han muc 100 sinh vien.\n");
            break;
        }
    }
    fclose(fp);

    if (n == 0) {
        printf("Khong co du lieu de hien thi!\n");
        return;
    }

    printf("\nDANH SACH SINH VIEN DOC TU FILE (readStudentsFromFileAndPrint)\n");
    printHeader();
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
    printFooter();
}
/**
 * Tìm kiếm sinh viên theo ID trong mảng students.
 * 
 * @param students Mảng các sinh viên
 * @param n Số lượng sinh viên trong mảng
 * @param id ID cần tìm kiếm
 * @return Con trỏ đến sinh viên có ID trùng khớp, hoặc NULL nếu không tìm thấy
 */
struct Student* findStudentByID(struct Student* students, int n, int id) {
    if (id < 0) return NULL; // Không tìm kiếm ID âm
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return &students[i];
        }
    }
    return NULL; // Không tìm thấy
}

void test_findStudentByID() {
    struct Student students[3] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 22, 2.9}
    };
    int n = 3;

    printf("\n===== TEST findStudentByID =====\n");
    
    // Trường hợp: ID tồn tại
    int testID1 = 2;
    struct Student* result1 = findStudentByID(students, n, testID1);
    if (result1) {
        printf("Test 1: Tim thay sinh vien ID = %d\n", testID1);
        printStudent(*result1);
    } else {
        printf("Test 1: Khong tim thay sinh vien ID = %d\n", testID1);
    }

    // Trường hợp: ID không tồn tại
    int testID2 = 5;
    struct Student* result2 = findStudentByID(students, n, testID2);
    if (result2) {
        printf("Test 2: Tim thay sinh vien ID = %d\n", testID2);
        printStudent(*result2);
    } else {
        printf("Test 2: Khong tim thay sinh vien ID = %d\n", testID2);
    }

    // Trường hợp: ID âm
    int testID3 = -10;
    struct Student* result3 = findStudentByID(students, n, testID3);
    if (result3) {
        printf("Test 3: Tim thay sinh vien ID = %d\n", testID3);
        printStudent(*result3);
    } else {
        printf("Test 3: Khong tim thay sinh vien ID = %d (ID am)\n", testID3);
    }
}
float calcAverageGPA(struct Student* students, int n) {
    if (n <= 0 || students == NULL) return 0.0f;
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

void test_calcAverageGPA() {
    printf("\n===== TEST calcAverageGPA =====\n");
    // Trường hợp: Danh sách 10 sinh viên với GPA khác nhau
    struct Student students[10] = {
        {1, "Nguyen Van A", 20, 2.5},
        {2, "Tran Thi B", 21, 3.2},
        {3, "Le Van C", 19, 4.0},
        {4, "Pham Thi D", 22, 3.6},
        {5, "Hoang Van E", 23, 2.8},
        {6, "Bui Thi F", 20, 3.0},
        {7, "Ngo Van G", 21, 3.9},
        {8, "Vu Thi H", 18, 2.7},
        {9, "Do Van I", 22, 3.4},
        {10, "Le Thi J", 20, 3.1}
    };

    float avgGPA = calcAverageGPA(students, 10);
    printf("Test 1: Average GPA của 10 sinh viên = %.2f\n", avgGPA);

    // Trường hợp: Danh sách rỗng
    struct Student emptyStudents[1]; // thực tế không cần cấp phát, chỉ cần NULL hoặc n=0
    float avgGPA_empty = calcAverageGPA(NULL, 0);
    printf("Test 2: Average GPA danh sách rỗng (NULL, n=0) = %.2f\n", avgGPA_empty);

    // Thử với mảng cấp phát nhưng n=0
    avgGPA_empty = calcAverageGPA(emptyStudents, 0);
    printf("Test 3: Average GPA danh sách rỗng (array, n=0) = %.2f\n", avgGPA_empty);
}
// Hàm tạo 10 sinh viên giả lập để test
void initSampleStudents(struct Student* students, int* n) {
    *n = 10;
    students[0] = (struct Student){1, "Nguyen Van A", 20, 2.5};
    students[1] = (struct Student){2, "Tran Thi B", 21, 3.2};
    students[2] = (struct Student){3, "Le Van C", 19, 4.0};
    students[3] = (struct Student){4, "Pham Thi D", 22, 3.6};
    students[4] = (struct Student){5, "Hoang Van E", 23, 2.8};
    students[5] = (struct Student){6, "Bui Thi F", 20, 3.0};
    students[6] = (struct Student){7, "Ngo Van G", 21, 3.9};
    students[7] = (struct Student){8, "Vu Thi H", 18, 2.7};
    students[8] = (struct Student){9, "Do Van I", 22, 3.4};
    students[9] = (struct Student){10, "Le Thi J", 20, 3.1};
}
void printMenu() {
    printf("\n===== Student Manager =====\n");
    printf("1. Nhập sinh viên\n");
    printf("2. In danh sách\n");
    printf("3. Ghi file\n");
    printf("4. Đọc file\n");
    printf("5. Tìm kiếm\n");
    printf("6. Sắp xếp\n");
    printf("7. Thêm sinh viên\n");
    printf("8. Xóa sinh viên\n");
    printf("0. Thoát\n");
    printf("===========================\n");
}

// Hàm nhập danh sách sinh viên từ bàn phím
void inputStudents(struct Student* students, int* n) {
    printf("Nhập số lượng sinh viên: ");
    scanf("%d", n);
    for (int i = 0; i < *n; i++) {
        printf("Nhập thông tin sinh viên thứ %d:\n", i+1);
        printf("  ID: ");
        scanf("%d", &students[i].id);
        printf("  Họ tên: ");
        getchar(); // clear buffer
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = 0; // remove trailing newline
        printf("  Tuổi: ");
        scanf("%d", &students[i].age);
        printf("  GPA: ");
        scanf("%f", &students[i].gpa);
    }
}

// Hàm in danh sách sinh viên ra màn hình
void printStudents(struct Student* students, int n) {
    printf("Danh sách sinh viên:\n");
    for (int i = 0; i < n; i++) {
        printf("%d. ID: %d, Tên: %s, Tuổi: %d, GPA: %.2f\n",
            i+1, students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

// Hàm ghi danh sách sinh viên ra file
void writeToFile(struct Student* students, int n, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        printf("Không thể mở file để ghi.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d,%s,%d,%.2f\n",
            students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fclose(f);
    printf("Đã ghi danh sách sinh viên ra file '%s'.\n", filename);
}

// Hàm đọc danh sách sinh viên từ file
int readFromFile(struct Student* students, int* n, const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("Không thể mở file để đọc.\n");
        return 0;
    }
    *n = 0;
    while (!feof(f)) {
        struct Student s;
        int ret = fscanf(f, "%d,%49[^,],%d,%f\n",
                &s.id, s.name, &s.age, &s.gpa);
        if (ret == 4) {
            students[*n] = s;
            (*n)++;
        }
    }
    fclose(f);
    printf("Đã đọc %d sinh viên từ file '%s'.\n", *n, filename);
    return *n;
}

// Hàm tìm kiếm sinh viên theo tên (có thể mở rộng theo các trường khác)
void searchStudents(struct Student* students, int n) {
    char keyword[50];
    printf("Nhập tên cần tìm: ");
    getchar();
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(students[i].name, keyword)) {
            printf("ID: %d, Tên: %s, Tuổi: %d, GPA: %.2f\n",
                students[i].id, students[i].name, students[i].age, students[i].gpa);
            found = 1;
        }
    }
    if (!found) printf("Không tìm thấy sinh viên nào phù hợp.\n");
}

// Hàm sắp xếp sinh viên theo GPA giảm dần
void sortStudentsByGPA(struct Student* students, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            if (students[i].gpa < students[j].gpa) {
                struct Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
    printf("Đã sắp xếp sinh viên theo GPA giảm dần.\n");
}

// Hàm thêm sinh viên vào cuối danh sách
void addStudent(struct Student* students, int* n) {
    struct Student s;
    printf("Nhập thông tin sinh viên mới:\n");
    printf("  ID: ");
    scanf("%d", &s.id);
    printf("  Họ tên: ");
    getchar();
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;
    printf("  Tuổi: ");
    scanf("%d", &s.age);
    printf("  GPA: ");
    scanf("%f", &s.gpa);

    students[*n] = s;
    (*n)++;
    printf("Đã thêm sinh viên mới.\n");
}

// Hàm xóa sinh viên theo ID
void deleteStudentByID(struct Student* students, int* n) {
    int id;
    printf("Nhập ID sinh viên muốn xóa: ");
    scanf("%d", &id);
    int found = 0;
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            found = 1;
            for (int j = i; j < (*n)-1; j++) {
                students[j] = students[j+1];
            }
            (*n)--;
            printf("Đã xóa sinh viên có ID %d.\n", id);
            break;
        }
    }
    if (!found) {
        printf("Không tìm thấy sinh viên có ID %d.\n", id);
    }
}

// Giải thích luồng chạy chương trình
/*
Chương trình quản lý sinh viên bao gồm các chức năng:
1. Người dùng được hiển thị một menu để lựa chọn các chức năng.
2. Lựa chọn menu được nhập từ bàn phím và thực hiện chức năng tương ứng:
    - Nhập sinh viên: cho phép nhập dữ liệu các sinh viên.
    - In danh sách: in ra danh sách tất cả sinh viên hiện tại.
    - Ghi file: lưu danh sách sinh viên hiện tại ra file.
    - Đọc file: đọc danh sách sinh viên từ file vào bộ nhớ.
    - Tìm kiếm: tìm kiếm sinh viên dựa trên tên.
    - Sắp xếp: sắp xếp danh sách sinh viên theo GPA giảm dần.
    - Thêm sinh viên: thêm một sinh viên mới vào cuối danh sách.
    - Xóa sinh viên: xóa một sinh viên theo ID.
    - Thoát: kết thúc chương trình.
3. Menu sẽ lặp lại cho đến khi người dùng chọn '0' để thoát.
4. Để thuận tiện cho việc test, chương trình có thể khởi tạo sẵn 10 sinh viên mẫu.
*/

// Hàm main
int main() {
    struct Student students[100];
    int n = 0;
    // Sinh dữ liệu 10 sinh viên giả lập để test
    initSampleStudents(students, &n);

    int choice;
    char filename[100] = "students.txt";
    do {
        printMenu();
        printf("Chọn chức năng: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Nhập danh sách sinh viên từ bàn phím (ghi đè list)
                inputStudents(students, &n);
                break;
            case 2:
                // In danh sách sinh viên
                printStudents(students, n);
                break;
            case 3:
                // Ghi danh sách sinh viên ra file
                writeToFile(students, n, filename);
                break;
            case 4:
                // Đọc danh sách sinh viên từ file
                readFromFile(students, &n, filename);
                break;
            case 5:
                // Tìm kiếm sinh viên theo tên
                searchStudents(students, n);
                break;
            case 6:
                // Sắp xếp sinh viên theo GPA giảm dần
                sortStudentsByGPA(students, n);
                break;
            case 7:
                // Thêm một sinh viên mới
                addStudent(students, &n);
                break;
            case 8:
                // Xóa sinh viên theo ID
                deleteStudentByID(students, &n);
                break;
            case 0:
                printf("Thoát chương trình.\n");
                break;
            default:
                printf("Lựa chọn không hợp lệ. Vui lòng thử lại.\n");
        }
    } while (choice != 0);

    return 0;
}

