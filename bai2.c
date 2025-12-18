#include <stdio.h>
#include <string.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

int main() {
    struct Student students[5];
    int n;
    
    // Nhập số lượng sinh viên (tối đa 5)
    printf("Nhap so luong sinh vien (toi da 5): ");
    scanf("%d", &n);
    
    // Kiểm tra số lượng hợp lệ
    if (n < 1 || n > 5) {
        printf("So luong sinh vien phai tu 1 den 5!\n");
        return 1;
    }
    
    // Nhập thông tin từng sinh viên (định dạng: ID Name Age GPA)
    printf("\nNhap thong tin sinh vien (moi dong: ID Ten Tuoi GPA):\n");
    for (int i = 0; i < n; i++) {
        scanf("%d %49s %d %f", 
              &students[i].id, 
              students[i].name, 
              &students[i].age, 
              &students[i].gpa);
    }
    
    // In tiêu đề bảng
    printf("\n");
    printf("+------+------------------+------+------+\n");
    printf("|  ID  |      Ten         | Tuoi |  GPA |\n");
    printf("+------+------------------+------+------+\n");
    
    // In thông tin từng sinh viên
    for (int i = 0; i < n; i++) {
        printf("| %-4d | %-16s | %-4d | %4.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    // In dòng kết thúc bảng
    printf("+------+------------------+------+------+\n");
    printf("\n");
    
    return 0;
}


