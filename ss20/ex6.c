#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

#define MAX_STUDENTS 50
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

void add_student(struct Student students[], int *current_count) {
    if (*current_count >= MAX_STUDENTS) {
        printf("\n=> LOI: Mang da day, khong the them sinh vien moi.\n");
        return;
    }

    int index = *current_count;

    printf("\n\n--- CHUC NANG THEM SINH VIEN MOI ---\n");
    
    printf("Nhap ID sinh vien moi: ");
    if (scanf("%d", &students[index].id) != 1) {
        printf("Loi: ID khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer(); 
    
    printf("Nhap Ten (name): ");
    if (fgets(students[index].name, NAME_SIZE, stdin) == NULL) return;
    students[index].name[strcspn(students[index].name, "\n")] = 0;

    printf("Nhap Tuoi (age): ");
    if (scanf("%d", &students[index].age) != 1) {
        printf("Loi: Tuoi khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    printf("Nhap So dien thoai (phoneNumber): ");
    if (fgets(students[index].phoneNumber, PHONE_SIZE, stdin) == NULL) return;
    students[index].phoneNumber[strcspn(students[index].phoneNumber, "\n")] = 0;
    
    (*current_count)++; 
    printf("\n=> DA THEM SINH VIEN MOI THANH CONG (ID: %d).\n", students[index].id);
}

int main() {
    struct Student students[MAX_STUDENTS] = {
        {1, "Nguyen Van A", 20, "0901234567"},
        {2, "Tran Thi B", 22, "0918765432"},
        {3, "Le Van C", 19, "0983344555"},
        {4, "Pham Thi D", 21, "0971122333"},
        {5, "Hoang Van E", 20, "0969988777"}
    }; 
    
    int current_student_count = 5;

    printf("=== DANH SACH SINH VIEN BAN DAU ===");
    print_students(students, current_student_count);

    add_student(students, &current_student_count);

    printf("\n=== DANH SACH SINH VIEN SAU KHI THEM MOI ===");
    print_students(students, current_student_count);
    
    printf("\nKet thuc chuong trinh.\n");

    return EXIT_SUCCESS;
}
