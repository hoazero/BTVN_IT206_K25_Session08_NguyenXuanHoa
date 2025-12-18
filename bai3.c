#include <stdio.h>
#include <string.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm lưu danh sách sinh viên vào file students.txt
void saveToFile(struct Student students[], int n, const char* filename) {
    FILE *file = fopen(filename, "w");
    
    if (file == NULL) {
        printf("Khong the mo file %s de ghi!\n", filename);
        return;
    }
    
    // Ghi thông tin từng sinh viên vào file
    for (int i = 0; i < n; i++) {
        fprintf(file, "%d %s %d %g\n", 
                students[i].id, 
                students[i].name, 
                students[i].age, 
                students[i].gpa);
    }
    
    fclose(file);
    printf("Da luu %d sinh vien vao file %s thanh cong!\n", n, filename);
}

int main() {
    // Khởi tạo 3 sinh viên (từ bài 1)
    struct Student students[3] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2}
    };
    
    // Lưu danh sách sinh viên vào file students.txt
    saveToFile(students, 3, "students.txt");
    
    return 0;
}

