// Hàm sắp xếp mảng sinh viên theo GPA tăng dần (bubble sort)
// Bubble sort: Liên tục duyệt qua mảng, mỗi lần so sánh cặp cạnh nhau. Nếu trước lớn hơn sau thì hoán đổi vị trí. Lặp lại cho đến khi không còn hoán đổi nào nữa.

void sortStudentsByGPA(struct Student* students, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (students[j].gpa > students[j+1].gpa) {
                // Hoán đổi 2 sinh viên
                struct Student tmp = students[j];
                students[j] = students[j+1];
                students[j+1] = tmp;
            }
        }
    }
}

// --- Giải thích thuật toán bubble sort ---
// 1. Duyệt từng cặp sinh viên kề nhau trong mảng.
// 2. Nếu sinh viên đứng trước có GPA lớn hơn sinh viên đứng sau, hoán đổi vị trí.
// 3. Sau mỗi vòng lặp ngoài, phần tử có GPA lớn nhất "nổi" lên cuối danh sách chưa sắp xếp.
// 4. Lặp lại đến khi mảng được sắp xếp.

// ----- Các test case mẫu: -----

// Test 1: GPA bằng nhau
/*
struct Student test1[] = {
    {1, "A", 20, 3.0},
    {2, "B", 21, 3.0},
    {3, "C", 22, 3.0}
};
// Kết quả mong đợi: Giữ nguyên thứ tự ban đầu.
*/

// Test 2: GPA tăng dần sẵn
/*
struct Student test2[] = {
    {1, "A", 20, 2.5},
    {2, "B", 21, 3.1},
    {3, "C", 22, 3.5}
};
// Kết quả mong đợi: Giữ nguyên thứ tự ban đầu.
*/

// Test 3: GPA ngẫu nhiên
/*
struct Student test3[] = {
    {1, "A", 20, 3.2},
    {2, "B", 21, 2.8},
    {3, "C", 22, 3.8},
    {4, "D", 23, 3.1}
};
// Kết quả mong đợi sau sắp xếp: B (2.8), D (3.1), A (3.2), C (3.8)
*/
/*
    Dưới đây là các hàm giúp:
    1. Sinh dữ liệu giả cho 3 lớp (classA.txt, classB.txt, classC.txt).
    2. Đọc tên file do người dùng nhập và hiển thị danh sách sinh viên trong file đó.
    Đã bổ sung comment hướng dẫn chi tiết cho từng bước xử lý file.
*/

// Định nghĩa struct Student nếu chưa có
#ifndef STUDENT_STRUCT_DEFINED
#define STUDENT_STRUCT_DEFINED
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};
#endif

// Hàm sinh dữ liệu giả cho 3 lớp và ghi vào file riêng
void generateSampleClasses() {
    // ---------- Class A -----------
    struct Student classA[] = {
        {101, "Nguyen Van A", 20, 3.2},
        {102, "Tran Thi B", 21, 3.5},
        {103, "Le Van C", 20, 2.9}
    };

    FILE *fpA = fopen("classA.txt", "w");
    if (fpA != NULL) {
        for (int i = 0; i < 3; i++) {
            // Ghi từng sinh viên ra file với định dạng: id,name,age,gpa
            fprintf(fpA, "%d,%s,%d,%.2f\n", classA[i].id, classA[i].name, classA[i].age, classA[i].gpa);
        }
        fclose(fpA);
    }

    // ---------- Class B -----------
    struct Student classB[] = {
        {201, "Pham Hoang D", 22, 3.7},
        {202, "Vo Thi E", 19, 3.1},
        {203, "Bui Quang F", 21, 2.8}
    };

    FILE *fpB = fopen("classB.txt", "w");
    if (fpB != NULL) {
        for (int i = 0; i < 3; i++) {
            fprintf(fpB, "%d,%s,%d,%.2f\n", classB[i].id, classB[i].name, classB[i].age, classB[i].gpa);
        }
        fclose(fpB);
    }

    // ---------- Class C -----------
    struct Student classC[] = {
        {301, "Dang Minh G", 20, 3.3},
        {302, "Le Thi H", 20, 3.0},
        {303, "Pham Quang I", 19, 3.9}
    };

    FILE *fpC = fopen("classC.txt", "w");
    if (fpC != NULL) {
        for (int i = 0; i < 3; i++) {
            fprintf(fpC, "%d,%s,%d,%.2f\n", classC[i].id, classC[i].name, classC[i].age, classC[i].gpa);
        }
        fclose(fpC);
    }
    printf("Đã sinh dữ liệu giả cho classA.txt, classB.txt, classC.txt\n");
}

// Hàm đọc tên file từ người dùng và hiển thị danh sách sinh viên trong file
void loadClassFromFileAndDisplay() {
    char filename[100];
    printf("Nhap ten file lop can doc (VD: classA.txt, classB.txt, classC.txt): ");
    scanf("%99s", filename);

    // Mở file theo tên người dùng nhập
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Khong the mo file %s!\n", filename);
        return;
    }

    struct Student students[100];
    int n = 0;

    // Đọc từng dòng dữ liệu, mỗi dòng một sinh viên
    while (fscanf(fp, "%d,%49[^,],%d,%f\n", 
                &students[n].id, 
                students[n].name, 
                &students[n].age, 
                &students[n].gpa) == 4) {
        n++;
        // Kiểm tra không vượt quá kích thước mảng tạm
        if (n >= 100) break;
    }
    fclose(fp);

    if (n == 0) {
        printf("Khong co du lieu trong file %s!\n", filename);
        return;
    }

    // In header bảng
    printf("\nDANH SACH SINH VIEN TRONG FILE %s\n", filename);
    printf("+-----+--------------------+-----+------+\n");
    printf("| ID  | Ten                | Tuoi| GPA  |\n");
    printf("+-----+--------------------+-----+------+\n");

    // In từng sinh viên
    for (int i = 0; i < n; i++) {
        printf("| %-3d | %-18s | %-3d | %-4.2f |\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    printf("+-----+--------------------+-----+------+\n");
}

/*
 * Ví dụ cách sử dụng trong hàm main hoặc test:
 *
 * int main() {
 *     // Sinh dữ liệu mẫu cho các lớp
 *     generateSampleClasses();
 *
 *     // Cho phép người dùng nhập tên file lớp để đọc và hiển thị sinh viên
 *     loadClassFromFileAndDisplay();
 *
 *     return 0;
 * }
 *
 */

