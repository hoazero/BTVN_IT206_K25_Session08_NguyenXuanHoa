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
 * Hàm sắp xếp danh sách sinh viên theo GPA giảm dần sử dụng Bubble Sort
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Số lượng sinh viên trong mảng
 * 
 * THUẬT TOÁN BUBBLE SORT:
 * - Ý tưởng: So sánh từng cặp phần tử liền kề và đổi chỗ nếu chúng không đúng thứ tự
 * - Cách hoạt động:
 *   1. Duyệt qua mảng từ đầu đến cuối
 *   2. So sánh phần tử hiện tại với phần tử kế tiếp
 *   3. Nếu phần tử trước có GPA nhỏ hơn phần tử sau, đổi chỗ chúng
 *   4. Lặp lại quá trình này n lần (n là số phần tử)
 *   5. Sau mỗi lần lặp, phần tử có GPA lớn nhất sẽ "nổi" lên cuối mảng
 * - Độ phức tạp: O(n²) trong trường hợp xấu nhất
 * - Ưu điểm: Dễ hiểu, dễ implement
 * - Nhược điểm: Chậm với dữ liệu lớn
 */
void sortByGPADescending(struct Student students[], int n) {
    int i, j;
    struct Student temp;
    
    // Duyệt qua mảng n lần
    for (i = 0; i < n - 1; i++) {
        // So sánh từng cặp phần tử liền kề
        for (j = 0; j < n - i - 1; j++) {
            // Nếu GPA của sinh viên trước nhỏ hơn GPA của sinh viên sau
            // thì đổi chỗ để sắp xếp giảm dần
            if (students[j].gpa < students[j + 1].gpa) {
                // Đổi chỗ hai sinh viên
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

// Hàm đọc danh sách sinh viên từ file
int readStudentsFromFile(struct Student students[], const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Khong the mo file %s\n", filename);
        return 0;
    }
    
    int count = 0;
    char line[200];
    
    while (fgets(line, sizeof(line), file) != NULL) {
        // Bỏ qua dòng trống
        if (line[0] == '\n' || line[0] == '\0') continue;
        
        // Đọc ID
        char *ptr = line;
        if (sscanf(ptr, "%d", &students[count].id) != 1) continue;
        
        // Tìm vị trí bắt đầu của tên (sau ID)
        while (*ptr != '\0' && (*ptr == ' ' || *ptr == '\t')) ptr++;
        while (*ptr != '\0' && *ptr != ' ' && *ptr != '\t') ptr++; // Bỏ qua ID
        while (*ptr != '\0' && (*ptr == ' ' || *ptr == '\t')) ptr++; // Bỏ qua khoảng trắng
        
        // Đọc tên (có thể có nhiều từ)
        int nameStart = ptr - line;
        int nameLen = 0;
        char *nameEnd = ptr;
        
        // Tìm vị trí kết thúc của tên (trước số tuổi)
        while (*nameEnd != '\0' && !(*nameEnd >= '0' && *nameEnd <= '9')) {
            nameEnd++;
        }
        nameEnd--; // Lùi lại một ký tự
        
        // Copy tên
        while (nameEnd > ptr && (*nameEnd == ' ' || *nameEnd == '\t')) nameEnd--;
        nameLen = nameEnd - ptr + 1;
        if (nameLen > 49) nameLen = 49;
        strncpy(students[count].name, ptr, nameLen);
        students[count].name[nameLen] = '\0';
        
        // Đọc tuổi và GPA
        if (sscanf(nameEnd + 1, "%d %f", &students[count].age, &students[count].gpa) == 2) {
            count++;
            if (count >= 100) break;
        }
    }
    
    fclose(file);
    return count;
}

// Hàm in thông tin sinh viên
void printStudent(struct Student s) {
    printf("%d %s %d %.1f\n", s.id, s.name, s.age, s.gpa);
}

// Hàm in danh sách sinh viên
void printStudents(struct Student students[], int n) {
    printf("Danh sach sau khi sap xep:\n");
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
}

// TEST CASE 1: GPA bằng nhau
void testCaseEqualGPA() {
    printf("\n=== TEST CASE 1: GPA BANG NHAU ===\n");
    struct Student students[] = {
        {1, "An", 20, 8.0},
        {2, "Binh", 21, 8.0},
        {3, "Chi", 19, 8.0},
        {4, "Dung", 20, 8.0}
    };
    int n = 4;
    
    printf("Danh sach truoc khi sap xep:\n");
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
    
    sortByGPADescending(students, n);
    
    printf("\n");
    printStudents(students, n);
}

// TEST CASE 2: GPA tăng dần sẵn (cần sắp xếp ngược lại)
void testCaseAscendingGPA() {
    printf("\n=== TEST CASE 2: GPA TANG DAN SAN ===\n");
    struct Student students[] = {
        {1, "An", 20, 7.0},
        {2, "Binh", 21, 7.5},
        {3, "Chi", 19, 8.0},
        {4, "Dung", 20, 8.5},
        {5, "Em", 22, 9.0}
    };
    int n = 5;
    
    printf("Danh sach truoc khi sap xep (GPA tang dan):\n");
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
    
    sortByGPADescending(students, n);
    
    printf("\nDanh sach sau khi sap xep (GPA giam dan):\n");
    printStudents(students, n);
}

// TEST CASE 3: GPA ngẫu nhiên
void testCaseRandomGPA() {
    printf("\n=== TEST CASE 3: GPA NGAU NHIEN ===\n");
    struct Student students[] = {
        {1, "An", 20, 8.0},
        {2, "Binh", 21, 7.5},
        {3, "Chi", 19, 9.0},
        {4, "Dung", 20, 6.5},
        {5, "Em", 22, 8.5},
        {6, "Giang", 19, 7.0}
    };
    int n = 6;
    
    printf("Danh sach truoc khi sap xep (GPA ngau nhien):\n");
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
    
    sortByGPADescending(students, n);
    
    printf("\nDanh sach sau khi sap xep (GPA giam dan):\n");
    printStudents(students, n);
}

int main() {
    struct Student students[100];
    int n;
    
    // Đọc danh sách sinh viên từ file
    n = readStudentsFromFile(students, "students.txt");
    
    if (n > 0) {
        printf("=== DOC TU FILE students.txt ===\n");
        printf("Danh sach truoc khi sap xep:\n");
        for (int i = 0; i < n; i++) {
            printStudent(students[i]);
        }
        
        // Sắp xếp theo GPA giảm dần
        sortByGPADescending(students, n);
        
        printf("\n");
        printStudents(students, n);
    }
    
    // Chạy các test case
    testCaseEqualGPA();
    testCaseAscendingGPA();
    testCaseRandomGPA();
    
    return 0;
}

