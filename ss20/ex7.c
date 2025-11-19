#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

#define MAX_STUDENTS 50
#define ACTUAL_COUNT 5
#define NAME_SIZE 50
#define PHONE_SIZE 15

struct Student {
    int id;
    char name[NAME_SIZE];
    int age;
    char phoneNumber[PHONE_SIZE];
};

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void print_students(const struct Student students[], int count) {
    printf("\n\n==========================================\n");
    printf(" THONG TIN CUA TAT CA SINH VIEN (Tong: %d) \n", count);
    printf("==========================================\n");

    if (count == 0) {
        printf("Danh sach sinh vien hien dang trong.\n");
        return;
    }

    for (int i = 0; i < count; ++i) {
        printf("\n--- Sinh vien ID: %d ---\n", students[i].id);
        printf("Ten: %s\n", students[i].name);
        printf("Tuoi: %d\n", students[i].age);
        printf("So dien thoai: %s\n", students[i].phoneNumber);
    }
}

void delete_student(struct Student students[], int *current_count) {
    int search_id;
    int found_index = -1;

    if (*current_count == 0) {
        printf("\n=> LOI: Danh sach sinh vien dang trong, khong co gi de xoa.\n");
        return;
    }

    printf("\n\n--- CHUC NANG XOA SINH VIEN ---\n");
    printf("Nhap ID (Ma sinh vien) can xoa: ");
    
    if (scanf("%d", &search_id) != 1) {
        printf("Loi: ID khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer(); 

    for (int i = 0; i < *current_count; ++i) {
        if (students[i].id == search_id) {
            found_index = i;
            break;
        }
    }

    if (found_index == -1) {
        printf("\n=> KHONG TON TAI sinh vien voi ID %d trong mang.\n", search_id);
    } else {
        for (int i = found_index; i < (*current_count) - 1; ++i) {
            students[i] = students[i + 1];
        }
        
        (*current_count)--; 
        printf("\n=> DA XOA SINH VIEN ID %d THANH CONG.\n", search_id);
    }
}

int main() {
    struct Student students[MAX_STUDENTS] = {
        {1, "Nguyen Van A", 20, "0901234567"},
        {2, "Tran Thi B", 22, "0918765432"},
        {3, "Le Van C", 19, "0983344555"},
        {4, "Pham Thi D", 21, "0971122333"},
        {5, "Hoang Van E", 20, "0969988777"}
    }; 
    
    int current_student_count = ACTUAL_COUNT;

    printf("=== DANH SACH SINH VIEN BAN DAU ===");
    print_students(students, current_student_count);

    delete_student(students, &current_student_count);

    printf("\n=== DANH SACH SINH VIEN SAU KHI XOA ===");
    print_students(students, current_student_count);
    
    printf("\nKet thuc chuong trinh.\n");

    return EXIT_SUCCESS;
}
