#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

/**
 * Tính GPA trung bình của lớp
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Số lượng sinh viên trong mảng
 * @return GPA trung bình của lớp, -1 nếu danh sách rỗng
 * 
 * Hàm này tính tổng GPA của tất cả sinh viên và chia cho số lượng sinh viên
 * để có được GPA trung bình. Nếu danh sách rỗng (n <= 0), trả về -1.
 */
float calculateAverageGPA(struct Student students[], int n) {
    // Kiểm tra danh sách rỗng
    if (n <= 0) {
        return -1;
    }
    
    float sum = 0;
    // Tính tổng GPA của tất cả sinh viên
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    
    // Trả về GPA trung bình
    return sum / n;
}

// Hàm tạo 10 sinh viên giả lập với GPA khác nhau để kiểm thử
void generateTestStudents(struct Student students[]) {
    // 10 sinh viên với GPA khác nhau
    struct Student testData[] = {
        {1, "Nguyen Van A", 20, 8.0},
        {2, "Tran Thi B", 21, 7.8},
        {3, "Le Van C", 19, 9.2},
        {4, "Pham Thi D", 20, 8.0},
        {5, "Hoang Van E", 22, 7.5},
        {6, "Vu Thi F", 20, 8.8},
        {7, "Dang Van G", 21, 9.0},
        {8, "Bui Thi H", 19, 7.2},
        {9, "Do Van I", 20, 8.3},
        {10, "Ngo Thi K", 21, 8.7}
    };
    
    // Copy dữ liệu vào mảng students
    for (int i = 0; i < 10; i++) {
        students[i] = testData[i];
    }
}

// Hàm in thông tin sinh viên
void printStudent(struct Student s) {
    printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
           s.id, s.name, s.age, s.gpa);
}

// Hàm in danh sách sinh viên
void printStudents(struct Student students[], int n) {
    printf("Danh sach sinh vien:\n");
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
}

// Test case: trường hợp danh sách rỗng
void testEmptyList() {
    printf("\n=== TEST CASE: DANH SACH RONG ===\n");
    struct Student emptyList[10];
    int n = 0;
    
    float avgGPA = calculateAverageGPA(emptyList, n);
    
    if (avgGPA == -1) {
        printf("Test passed: Danh sach rong tra ve -1\n");
    } else {
        printf("Test failed: Danh sach rong khong tra ve -1\n");
    }
}

int main() {
    struct Student students[10];
    int n = 10;
    
    // Sinh 10 sinh viên giả lập với GPA khác nhau để kiểm thử
    generateTestStudents(students);
    
    // In danh sách sinh viên
    printStudents(students, n);
    
    // Tính GPA trung bình của lớp
    float avgGPA = calculateAverageGPA(students, n);
    
    // In kết quả
    printf("\nGPA trung binh cua lop la: %.2f\n", avgGPA);
    
    // Chạy test case: danh sách rỗng
    testEmptyList();
    
    return 0;
}

