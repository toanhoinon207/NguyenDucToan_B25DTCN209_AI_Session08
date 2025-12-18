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