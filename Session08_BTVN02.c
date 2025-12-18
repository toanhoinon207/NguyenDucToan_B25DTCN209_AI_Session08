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