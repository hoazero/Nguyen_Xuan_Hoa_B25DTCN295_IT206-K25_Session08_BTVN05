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

// Hàm đọc danh sách sinh viên từ file students.txt
int readFromFile(struct Student students[], int maxSize, const char* filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Khong the mo file %s de doc!\n", filename);
        return 0;
    }
    
    int count = 0;
    char line[200];
    
    // Đọc từng dòng trong file
    while (fgets(line, sizeof(line), file) != NULL && count < maxSize) {
        // Bỏ qua dòng trống
        if (line[0] == '\n' || line[0] == '\0') {
            continue;
        }
        
        // Parse dòng: id name age gpa
        int id, age;
        float gpa;
        char name[50] = "";
        
        // Đọc id đầu tiên
        int pos = 0;
        if (sscanf(line + pos, "%d", &id) != 1) {
            continue; // Bỏ qua dòng không hợp lệ
        }
        
        // Tìm vị trí sau id (bỏ qua khoảng trắng)
        while (line[pos] != '\0' && line[pos] != ' ') pos++;
        while (line[pos] == ' ') pos++;
        
        // Đọc tên (tất cả ký tự cho đến khi gặp số tiếp theo)
        int nameStart = pos;
        int nameEnd = pos;
        int foundDigit = 0;
        
        // Tìm vị trí kết thúc của tên (khi gặp số)
        for (int i = pos; line[i] != '\0'; i++) {
            if (line[i] >= '0' && line[i] <= '9') {
                // Kiểm tra xem có phải số đứng độc lập không (có khoảng trắng trước đó)
                if (i > pos && line[i-1] == ' ') {
                    nameEnd = i - 1;
                    foundDigit = 1;
                    break;
                }
            }
        }
        
        if (!foundDigit) {
            continue; // Không tìm thấy số tiếp theo
        }
        
        // Copy tên
        int nameLen = nameEnd - nameStart;
        if (nameLen > 0 && nameLen < 50) {
            strncpy(name, line + nameStart, nameLen);
            name[nameLen] = '\0';
            // Xóa khoảng trắng ở cuối tên
            while (nameLen > 0 && name[nameLen-1] == ' ') {
                name[nameLen-1] = '\0';
                nameLen--;
            }
        }
        
        // Đọc age và gpa từ vị trí sau tên
        if (sscanf(line + nameEnd, "%d %f", &age, &gpa) == 2) {
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }
    
    fclose(file);
    return count;
}

/**
 * Tìm kiếm sinh viên theo ID trong danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Số lượng sinh viên trong mảng
 * @param searchId ID cần tìm kiếm
 * @return Con trỏ đến sinh viên tìm thấy, NULL nếu không tìm thấy
 * 
 * Hàm này duyệt qua danh sách sinh viên và so sánh ID của từng sinh viên
 * với ID cần tìm. Nếu tìm thấy, trả về con trỏ đến sinh viên đó.
 * Nếu không tìm thấy hoặc ID không hợp lệ (âm), trả về NULL.
 */
struct Student* searchStudentById(struct Student students[], int n, int searchId) {
    // Kiểm tra ID hợp lệ (không âm)
    if (searchId < 0) {
        return NULL;
    }
    
    // Duyệt qua danh sách sinh viên
    for (int i = 0; i < n; i++) {
        if (students[i].id == searchId) {
            return &students[i]; // Trả về con trỏ đến sinh viên tìm thấy
        }
    }
    
    return NULL; // Không tìm thấy
}

// Hàm test các trường hợp tìm kiếm
void runTestCases(struct Student students[], int n) {
    printf("\n=== TEST CASES ===\n\n");
    
    // Test case 1: ID tồn tại
    printf("Test case 1: Tim ID ton tai (ID = 2)\n");
    struct Student* found1 = searchStudentById(students, n, 2);
    printf("Ket qua tim kiem:\n");
    if (found1 != NULL) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found1->id, found1->name, found1->age, found1->gpa);
    } else {
        printf("Not found\n");
    }
    
    // Test case 2: ID không tồn tại
    printf("\nTest case 2: Tim ID khong ton tai (ID = 99)\n");
    struct Student* found2 = searchStudentById(students, n, 99);
    printf("Ket qua tim kiem:\n");
    if (found2 != NULL) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found2->id, found2->name, found2->age, found2->gpa);
    } else {
        printf("Not found\n");
    }
    
    // Test case 3: ID âm
    printf("\nTest case 3: Tim ID am (ID = -1)\n");
    struct Student* found3 = searchStudentById(students, n, -1);
    printf("Ket qua tim kiem:\n");
    if (found3 != NULL) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found3->id, found3->name, found3->age, found3->gpa);
    } else {
        printf("Not found\n");
    }
}

int main() {
    struct Student students[10]; // Mảng chứa tối đa 10 sinh viên
    int n;
    
    // Đọc danh sách sinh viên từ file
    n = readFromFile(students, 10, "students.txt");
    
    if (n == 0) {
        printf("Khong co du lieu trong file hoac khong the doc duoc!\n");
        return 1;
    }
    
    // Chạy test cases
    runTestCases(students, n);
    
    // Chương trình chính: nhập ID từ người dùng
    printf("\n=== CHUONG TRINH CHINH ===\n");
    int searchId;
    printf("Nhap ID can tim: ");
    scanf("%d", &searchId);
    
    // Tìm kiếm sinh viên
    struct Student* found = searchStudentById(students, n, searchId);
    
    printf("Ket qua tim kiem:\n");
    if (found != NULL) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        printf("Not found\n");
    }
    
    return 0;
}

