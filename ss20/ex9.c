#include <stdio.h>
#include <string.h>
#include <stdlib.h> 
#include <ctype.h> 

#define MAX_DISHES 100
#define NAME_SIZE 50
#define INITIAL_COUNT 5

struct Dish {
    int id;
    char name[NAME_SIZE];
    float price;
};

struct Dish menu[MAX_DISHES] = {
    {1, "Pho Bo", 45.0},
    {2, "Bun Cha", 35.0},
    {3, "Banh Mi", 20.0},
    {4, "Com Tam", 50.0},
    {5, "Goi Cuon", 30.0}
};

int current_count = INITIAL_COUNT;



void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int mystricmp(const char *s1, const char *s2) {
    for (;;) {
        int c1 = tolower((unsigned char)*s1);
        int c2 = tolower((unsigned char)*s2);
        if (c1 != c2) {
            return c1 - c2;
        }
        if (c1 == '\0') {
            return 0;
        }
        s1++;
        s2++;
    }
}



void print_menu_list() {
    printf("\n\n=============== DANH SACH MON AN ===============\n");
    if (current_count == 0) {
        printf("Danh sach hien dang trong.\n");
        return;
    }
    for (int i = 0; i < current_count; i++) {
        printf("%d. id: %d, name: %s, price: %.2f\n", i + 1, menu[i].id, menu[i].name, menu[i].price);
    }
    printf("================================================\n");
}

void add_at_position() {
    int pos;
    if (current_count >= MAX_DISHES) {
        printf("\n=> LOI: Mang da day, khong the them.\n");
        return;
    }

    print_menu_list();
    printf("\nNhap vi tri muon them (1 den %d): ", current_count + 1);
    if (scanf("%d", &pos) != 1) { clear_input_buffer(); printf("Loi nhap lieu.\n"); return; }
    clear_input_buffer();

    if (pos < 1 || pos > current_count + 1) {
        printf("Vi tri khong hop le.\n");
        return;
    }
    pos--; 

    for (int i = current_count; i > pos; i--) {
        menu[i] = menu[i - 1];
    }

    printf("Nhap ID mon moi: ");
    if (scanf("%d", &menu[pos].id) != 1) { clear_input_buffer(); printf("Loi nhap lieu.\n"); return; }
    clear_input_buffer();

    printf("Nhap Ten mon moi: ");
    if (fgets(menu[pos].name, NAME_SIZE, stdin) == NULL) return;
    menu[pos].name[strcspn(menu[pos].name, "\n")] = 0;

    printf("Nhap Gia mon moi: ");
    if (scanf("%f", &menu[pos].price) != 1) { clear_input_buffer(); printf("Loi nhap lieu.\n"); return; }
    clear_input_buffer();

    current_count++;
    printf("\n=> DA THEM MON AN THANH CONG.\n");
}

void edit_at_position() {
    int pos;
    if (current_count == 0) { printf("Danh sach hien dang trong.\n"); return; }
    
    print_menu_list();
    printf("\nNhap vi tri mon an can sua (1 den %d): ", current_count);
    if (scanf("%d", &pos) != 1) { clear_input_buffer(); printf("Loi nhap lieu.\n"); return; }
    clear_input_buffer();

    if (pos < 1 || pos > current_count) {
        printf("Vi tri khong hop le.\n");
        return;
    }
    pos--; 

    printf("\n--- SUA MON AN VI TRI %d ---\n", pos + 1);
    
    printf("Nhap Ten moi (%s): ", menu[pos].name);
    if (fgets(menu[pos].name, NAME_SIZE, stdin) == NULL) return;
    menu[pos].name[strcspn(menu[pos].name, "\n")] = 0;

    printf("Nhap Gia moi (%.2f): ", menu[pos].price);
    if (scanf("%f", &menu[pos].price) != 1) { clear_input_buffer(); printf("Loi nhap lieu.\n"); return; }
    clear_input_buffer();

    printf("\n=> DA CAP NHAT MON AN THANH CÔNG.\n");
}

void delete_at_position() {
    int pos;
    if (current_count == 0) { printf("Danh sach hien dang trong.\n"); return; }

    print_menu_list();
    printf("\nNhap vi tri mon an can xoa (1 den %d): ", current_count);
    if (scanf("%d", &pos) != 1) { clear_input_buffer(); printf("Loi nhap lieu.\n"); return; }
    clear_input_buffer();

    if (pos < 1 || pos > current_count) {
        printf("Vi tri khong hop le.\n");
        return;
    }
    pos--; 

    for (int i = pos; i < current_count - 1; i++) {
        menu[i] = menu[i + 1];
    }

    current_count--;
    printf("\n=> DA XOA MON AN VI TRI %d THANH CONG.\n", pos + 1);
}

int compare_price_desc(const void *a, const void *b) {
    float price_a = ((struct Dish*)a)->price;
    float price_b = ((struct Dish*)b)->price;
    if (price_a < price_b) return 1;
    if (price_a > price_b) return -1;
    return 0;
}

int compare_price_asc(const void *a, const void *b) {
    float price_a = ((struct Dish*)a)->price;
    float price_b = ((struct Dish*)b)->price;
    if (price_a < price_b) return -1;
    if (price_a > price_b) return 1;
    return 0;
}

void sort_menu() {
    char choice;
    printf("\n--- CHON KIEU SAP XEP ---\n");
    printf("a. Giam dan theo price\n");
    printf("b. Tang dan theo price\n");
    printf("Chon (a/b): ");
    
    if (scanf(" %c", &choice) != 1) { clear_input_buffer(); printf("Loi nhap lieu.\n"); return; }
    clear_input_buffer();

    if (choice == 'a' || choice == 'A') {
        qsort(menu, current_count, sizeof(struct Dish), compare_price_desc);
        printf("\n=> SAP XEP GIAM DAN THEO PRICE THANH CONG.\n");
    } else if (choice == 'b' || choice == 'B') {
        qsort(menu, current_count, sizeof(struct Dish), compare_price_asc);
        printf("\n=> SAP XEP TANG DAN THEO PRICE THANH CONG.\n");
    } else {
        printf("Lua chon khong hop le.\n");
    }
}

void linear_search_by_name() {
    char search_name[NAME_SIZE];
    int found = 0;

    printf("\n--- TIM KIEM TUYEN TINH THEO TEN ---\n");
    printf("Nhap Ten mon an can tim: ");
    if (fgets(search_name, NAME_SIZE, stdin) == NULL) return;
    search_name[strcspn(search_name, "\n")] = 0; 
    
    printf("\nKet qua tim kiem:\n");
    for (int i = 0; i < current_count; i++) {
        if (mystricmp(menu[i].name, search_name) == 0) { 
            printf("Tim thay tai vi tri %d: ID: %d, Name: %s, Price: %.2f\n", i + 1, menu[i].id, menu[i].name, menu[i].price);
            found = 1;
        }
    }

    if (!found) {
        printf("=> KHONG TIM THAY mon an co ten '%s'.\n", search_name);
    }
}

void binary_search_by_name() {
    printf("\n--- TIM KIEM NHI PHAN THEO TEN ---\n");
    printf("=> Chuc nang tim kiem nhi phan theo ten doi hoi mang phai duoc sap xep theo ten (A-Z). \n");
    printf("=> Vui long su dung Tim kiem tuyen tinh (6a) de dam bao tim kiem day du.\n");
}




int main() {
    int choice;

    do {
        printf("\n\n==================== MENU ====================\n");
        printf("1. In ra gia tri cac phan tu (1. id: value)\n");
        printf("2. Them phan tu vao vi tri chi dinh\n");
        printf("3. Sua mot phan tu o vi tri chi dinh\n");
        printf("4. Xoa mot phan tu o vi tri chi dinh\n");
        printf("5. Sap xep cac phan tu (Theo price)\n");
        printf("6. Tim kiem phan tu theo name nhap vao\n");
        printf("7. Thoat\n");
        printf("==============================================\n");
        printf("Nhap lua chon cua ban: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Lua chon khong hop le. Vui long nhap lai.\n");
            choice = 0; 
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                print_menu_list();
                break;
            case 2:
                add_at_position();
                break;
            case 3:
                edit_at_position();
                break;
            case 4:
                delete_at_position();
                break;
            case 5:
                sort_menu();
                break;
            case 6: {
                char search_choice;
                printf("\n--- CHON KIEU TIM KIEM ---\n");
                printf("a. Tim kiem tuyen tinh\n");
                printf("b. Tim kiem nhi phan\n");
                printf("Chon (a/b): ");
                
                if (scanf(" %c", &search_choice) != 1) { clear_input_buffer(); printf("Loi nhap lieu.\n"); break; }
                clear_input_buffer();

                if (search_choice == 'a' || search_choice == 'A') {
                    linear_search_by_name();
                } else if (search_choice == 'b' || search_choice == 'B') {
                    binary_search_by_name();
                } else {
                    printf("Lua chon khong hop le.\n");
                }
                break;
            }
            case 7:
                printf("\n--- Ket thuc chuong trinh. --- \n");
                break;
            default:
                printf("Lua chon khong hop le.\n");
                break;
        }
    } while (choice != 7);

    return EXIT_SUCCESS;
}
