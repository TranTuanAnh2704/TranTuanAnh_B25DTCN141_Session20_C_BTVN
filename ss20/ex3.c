#include <stdio.h>
#include <string.h>

#define NAME_SIZE 50
#define PHONE_SIZE 15
#define NUM_STUDENTS 5

struct Student {
    char name[NAME_SIZE];
    int age;
    char phoneNumber[PHONE_SIZE];
};

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    struct Student students[NUM_STUDENTS];

    printf("==========================================\n");
    printf("    NHAP THONG TIN CUA %d SINH VIEN    \n", NUM_STUDENTS);
    printf("==========================================\n");

    for (int i = 0; i < NUM_STUDENTS; ++i) {
        printf("\n--- Nhap thong tin cho Sinh vien thu %d ---\n", i + 1);
        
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
    printf(" THONG TIN DA NHAP CUA TAT CA SINH VIEN \n");
    printf("==========================================\n");

    for (int i = 0; i < NUM_STUDENTS; ++i) {
        printf("\n--- Sinh vien thu %d ---\n", i + 1);
        printf("Ten: %s\n", students[i].name);
        printf("Tuoi: %d\n", students[i].age);
        printf("So dien thoai: %s\n", students[i].phoneNumber);
    }
    
    printf("\nKet thuc chuong trinh.\n");

    return 0;
}
