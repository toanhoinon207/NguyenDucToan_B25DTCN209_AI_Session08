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
