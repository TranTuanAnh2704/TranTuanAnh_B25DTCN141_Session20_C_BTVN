#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 50
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

struct Student {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    char phoneNumber[MAX_PHONE_LENGTH];
};

void printStudentList(struct Student students[], int size) {
    printf("\n--- Danh Sach Sinh Vien ---\n");
    printf("%-5s %-20s %-5s %-15s\n", "ID", "Ten", "Tuoi", "So Dien Thoai");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%-5d %-20s %-5d %-15s\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].phoneNumber);
    }
    printf("--------------------------------------------------\n");
}

int main() {
    struct Student studentList[MAX_STUDENTS] = {
        {1, "Nguyen Van A", 20, "0901234567"},
        {2, "Tran Thi B", 21, "0912345678"},
        {3, "Le Van C", 19, "0923456789"},
        {4, "Pham Thi D", 22, "0934567890"},
        {5, "Hoang Van E", 20, "0945678901"}
    };
    int currentSize = 5;

    struct Student newStudent;
    int insertPosition;

    if (currentSize >= MAX_STUDENTS) {
        printf("Danh sach sinh vien da day, khong the them.\n");
        return 1;
    }

    printf("Nhap vi tri can chen (tu 0 den %d): ", currentSize);
    scanf("%d", &insertPosition);

    while (getchar() != '\n');

    if (insertPosition < 0 || insertPosition > currentSize) {
        printf("Vi tri chen khong hop le.\n");
        return 1;
    }

    printf("Nhap thong tin sinh vien moi:\n");
    printf("Nhap ID: ");
    scanf("%d", &newStudent.id);
    while (getchar() != '\n');

    printf("Nhap Ten: ");
    fgets(newStudent.name, MAX_NAME_LENGTH, stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0;

    printf("Nhap Tuoi: ");
    scanf("%d", &newStudent.age);
    while (getchar() != '\n');

    printf("Nhap So Dien Thoai: ");
    fgets(newStudent.phoneNumber, MAX_PHONE_LENGTH, stdin);
    newStudent.phoneNumber[strcspn(newStudent.phoneNumber, "\n")] = 0;

    for (int i = currentSize; i > insertPosition; i--) {
        studentList[i] = studentList[i - 1];
    }

    studentList[insertPosition] = newStudent;
    currentSize++;

    printf("\nDa cap nhat danh sach.");
    printStudentList(studentList, currentSize);

    return 0;
}
