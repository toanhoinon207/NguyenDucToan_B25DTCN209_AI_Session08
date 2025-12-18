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