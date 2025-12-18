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