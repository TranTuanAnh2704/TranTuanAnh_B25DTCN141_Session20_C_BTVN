#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 50
#define ACTUAL_INPUT 5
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

int main() {
    struct Student students[MAX_STUDENTS]; 

    printf("==========================================\n");
    printf("    NHAP THONG TIN CUA %d SINH VIEN    \n", ACTUAL_INPUT);
    printf("==========================================\n");

    for (int i = 0; i < ACTUAL_INPUT; ++i) {
        students[i].id = i + 1; 

        printf("\n--- Nhap thong tin cho Sinh vien thu %d (ID: %d) ---\n", i + 1, students[i].id);
        
        printf("Nhap Ten (name): ");
        if (fgets(students[i].name, NAME_SIZE, stdin) == NULL) return 1;
        students[i].name[strcspn(students[i].name, "\n")] = 0;

        printf("Nhap Tuoi (age): ");
        if (scanf("%d", &students[i].age) != 1) return 1;
        clear_input_buffer();

        printf("Nhap So dien thoai (phoneNumber): ");
        if (fgets(students[i].phoneNumber, PHONE_SIZE, stdin) == NULL) return 1;
        students[i].phoneNumber[strcspn(students[i].phoneNumber, "\n")] = 0;
    }

    printf("\n\n==========================================\n");
    printf(" THONG TIN DA NHAP CUA %d SINH VIEN \n", ACTUAL_INPUT);
    printf("==========================================\n");

    for (int i = 0; i < ACTUAL_INPUT; ++i) {
        printf("\n--- Sinh vien ID: %d ---\n", students[i].id);
        printf("Ten: %s\n", students[i].name);
        printf("Tuoi: %d\n", students[i].age);
        printf("So dien thoai: %s\n", students[i].phoneNumber);
    }
    
    printf("\nKet thuc chuong trinh.\n");

    return 0;
}
