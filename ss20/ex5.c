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

    for (int i = 0; i < count; ++i) {
        printf("\n--- Sinh vien ID: %d ---\n", students[i].id);
        printf("Ten: %s\n", students[i].name);
        printf("Tuoi: %d\n", students[i].age);
        printf("So dien thoai: %s\n", students[i].phoneNumber);
    }
}

void edit_student(struct Student students[], int count) {
    int search_id;
    int found_index = -1;

    printf("\n\n--- CHUC NANG SUA THONG TIN SINH VIEN ---\n");
    printf("Nhap ID sinh vien can tim kiem va sua: ");
    
    if (scanf("%d", &search_id) != 1) {
        printf("Loi: ID khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer(); 

    for (int i = 0; i < count; ++i) {
        if (students[i].id == search_id) {
            found_index = i;
            break;
        }
    }

    if (found_index == -1) {
        printf("\n=> KHONG TIM THAY sinh vien voi ID %d trong mang.\n", search_id);
    } else {
        printf("\n=> TIM THAY sinh vien (ID %d). Tien hanh chinh sua:\n", search_id);
        
        printf("Nhap Ten moi (name): ");
        if (fgets(students[found_index].name, NAME_SIZE, stdin) == NULL) return;
        students[found_index].name[strcspn(students[found_index].name, "\n")] = 0;

        printf("Nhap Tuoi moi (age): ");
        if (scanf("%d", &students[found_index].age) != 1) {
            printf("Loi: Tuoi khong hop le. Khong the sua.\n");
            clear_input_buffer();
            return;
        }
        clear_input_buffer();

        printf("\n=> THONG TIN SINH VIEN ID %d DA DUOC CAP NHAT.\n", search_id);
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
    
    printf("=== DANH SACH SINH VIEN BAN DAU ===");
    print_students(students, ACTUAL_COUNT);

    edit_student(students, ACTUAL_COUNT);

    printf("\n=== DANH SACH SINH VIEN SAU KHI CHINH SUA ===");
    print_students(students, ACTUAL_COUNT);
    
    printf("\nKet thuc chuong trinh.\n");

    return EXIT_SUCCESS;
}
