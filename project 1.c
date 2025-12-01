#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Cau truc luu thong tin hang hoa
typedef struct {
    char productId[20];   // Ma hang hoa
    char name[50];        // Ten hang hoa
    int qty;              // So luong ton kho
    char unit[20];        // Ðon von vi hang hoa
    int status;           // Trang thai (1: Con su dung, 0: Da het han)
} Material;

// Cau truc luu thong tin giao dich
typedef struct {
    char transId[20];      // Ma giao dich
    char productId[20];    // Ma hang hoa
    char type[5];          // Kieu xuat/nhap (IN=nhap/OUT=xuat)
    int amount;            // So luong nhap hoac xuat
    char date[20];         // Ngay giao dich
} Transaction;

// Nguyen ham mau
void clearInput();
int is_empty(const char *str);
void inputString(const char *message, char *buffer, int size);
int getNumber(char suggest[], int min, int max);
int getPositiveNumber(char suggest[]);
int findMaterialById(const char *id);
void initMerchandise();
void createNewMaterial();
void updateExistedProduct();
void managementStatus();
void findMaterial();
void findMaterialByName();
void listMaterials(int itemPerPage);
void sortMaterials();
void generateTransId(char *outId);
void getCurrentDate(char *outDate);
void inOutTransaction();
void historyTransactions();

// Mang luu danh sach hang hoa
Material materials[100];
int materialCount = 0;

// Mang luu danh sach giao dich
Transaction transactions[100];
int transactionCount = 0;


// MAIN MENU
int main() {
    int choice;
    initMerchandise(); // Khoi tao du lieu mau


    do {
        printf("||==========QUAN LY CUA HANG==========||\n");
        printf("|| 1. Them mat hang moi               ||\n");
        printf("|| 2. Cap nhat thong tin              ||\n");
        printf("|| 3. Quan ly trang thai              ||\n");
        printf("|| 4. Tra cuu                         ||\n");
        printf("|| 5. Danh sach (phan theo trang)     ||\n");
        printf("|| 6. Sap xep danh sach hang hoa      ||\n");
        printf("|| 7. Giao dich                       ||\n");
        printf("|| 8. Lich su giao dich               ||\n");
        printf("|| 0. Thoat                           ||\n");
        printf("||====================================||\n");

        choice = getNumber("Nhap lua chon", 0, 8);

        switch (choice) {
            case 1:
                createNewMaterial();
                break;
            case 2:
                updateExistedProduct();
                break;
            case 3:
                managementStatus();
                break;
            case 4: {
                printf("1. Tim theo ma hang\n");
                printf("2. Tim theo ten hang\n");
                int opt = getNumber("Chon kieu tim kiem", 1, 2);

                if (opt == 1) findMaterial();
                else findMaterialByName();
                break;
            }
            case 5:
                listMaterials(5);
                break;
            case 6:
                sortMaterials();
                break;
            case 7:
            	inOutTransaction();
                break;
            case 8:
            	historyTransactions();
                break;
            case 0:
                printf("Thoat chuong trinh\n");
                break;
            default:
                printf("Lua chon khong hop le\n");
        }
    } while (choice != 0);
    return 0;
}

// Xoa bo dem input
void clearInput() {
    while (getchar() != '\n');
}

// Kiem tra chuoi rong hoac khoang trang
int is_empty(const char *str) {
    if (!str) return 1;
    while (*str) {
        if (!isspace((unsigned char)*str)) return 0;
        str++;
    }
    return 1;
}

// Ham nhap chuoi, kiem tra rong
void inputString(const char *message, char *buffer, int size) {
    while (1) {
        printf("%s", message);
        if (!fgets(buffer, size, stdin)) { buffer[0] = '\0'; }
        buffer[strcspn(buffer, "\n")] = '\0';

        if (is_empty(buffer))
            printf("Khong duoc de trong. Nhap lai.\n");
        else
            break;
    }
}

// Ham nhap so nguyen trong khoang min-max
int getNumber(char suggest[], int min, int max) {
    char string[50];
    int number;

    while (1) {
        printf("%s (tu %d den %d): ", suggest, min, max);
        if (!fgets(string, sizeof(string), stdin)) { string[0] = '\0'; }
        string[strcspn(string, "\n")] = '\0';

        if (is_empty(string)) {
            printf("Khong duoc de trong!\n");
            continue;
        }

        // Kiem tra co phai so hay khong
        int ok = 1;
        for (int i = 0; i < (int)strlen(string); i++) {
            if (!isdigit((unsigned char)string[i])) { ok = 0; break; }
        }
        if (!ok) {
            printf("Vui long nhap so nguyen!\n");
            continue;
        }

        number = atoi(string);

        if (number < min || number > max) {
            printf("So phai trong khoang (%d - %d)!\n", min, max);
            continue;
        }
        return number;
    }
}

// Ham nhap so nguyen >=0
int getPositiveNumber(char suggest[]) {
    char string[50];
    int number;

    while (1) {
        printf("%s: ", suggest);
        if (!fgets(string, sizeof(string), stdin)) { string[0] = '\0'; }
        string[strcspn(string, "\n")] = '\0';

        if (is_empty(string)) {
            printf("Khong duoc de trong!\n");
            continue;
        }

        int ok = 1;
        for (int i = 0; i < (int)strlen(string); i++) {
            if (!isdigit((unsigned char)string[i])) { ok = 0; break; }
        }

        if (!ok) {
            printf("Vui long nhap so nguyen!\n");
            continue;
        }

        number = atoi(string);

        if (number < 0) {
            printf("So luong phai >= 0!\n");
            continue;
        }

        return number;
    }
}

// Tim vi tri hang hoa theo ma hang
int findMaterialById(const char *id) {
    for (int i = 0; i < materialCount; i++) {
        if (strcmp(materials[i].productId, id) == 0)
            return i;
    }
    return -1;
}

// Khoi tao san 20 hang hoa
void initMerchandise() {
    Material sample[20] = {
        {"P001", "Ga", 50, "kg", 1},
        {"P002", "Bo", 30, "kg", 1},
        {"P003", "Heo", 20, "kg", 1},
        {"P004", "Ca", 40, "kg", 1},
        {"P005", "Tom", 60, "kg", 1},
        {"P006", "Sua", 100, "lit", 1},
        {"P007", "Banh mi", 200, "cai", 1},
        {"P008", "Banh ngot", 150, "cai", 1},
        {"P009", "Rau cai", 70, "kg", 1},
        {"P010", "Ca rot", 80, "kg", 1},
        {"P011", "Dua leo", 60, "kg", 1},
        {"P012", "Tom", 55, "kg", 1},
        {"P013", "Gao", 500, "kg", 1},
        {"P014", "Duong", 400, "kg", 1},
        {"P015", "Muoi", 300, "kg", 1},
        {"P016", "Tra", 250, "goi", 1},
        {"P017", "Cafe", 150, "goi", 1},
        {"P018", "Nuoc ngot", 200, "chai", 1},
        {"P019", "Bia", 180, "chai", 1},
        {"P020", "Ruou vang", 120, "chai", 1}
    };

    for (int i = 0; i < 20; i++) {
        materials[materialCount++] = sample[i];
    }
}

// Them hang hoa moi
void createNewMaterial() {
    Material m;
    m.status = 1;

    // Nhap ma hang
    while (1) {
        inputString("Nhap ma hang hoa: ", m.productId, sizeof(m.productId));
        if (findMaterialById(m.productId) != -1) {
            printf("Ma hang hoa da ton tai. Nhap lai.\n");
            continue;
        }
        break;
    }

    // Nhap ten hang
    inputString("Nhap ten hang hoa: ", m.name, sizeof(m.name));

    // Nhap so luong
    m.qty = getPositiveNumber("Nhap so luong ton kho");

    // Nhap don vi
    inputString("Nhap don vi hang hoa: ", m.unit, sizeof(m.unit));

    materials[materialCount++] = m;

    printf("Them moi hang hoa thanh cong.\n");
}

// Cap nhat thong tin 1 hang hoa
void updateExistedProduct() {
    char id[20];
    inputString("Nhap ma hang hoa can cap nhat: ", id, sizeof(id));

    int index = findMaterialById(id);
    if (index == -1) {
        printf("Vat tu %s khong ton tai.\n", id);
        return;
    }

    Material *m = &materials[index];

    inputString("Nhap ten hang hoa moi: ", m->name, sizeof(m->name));
    m->qty = getPositiveNumber("Nhap so luong moi");
    inputString("Nhap don vi moi: ", m->unit, sizeof(m->unit));

    printf("Cap nhat hang hoa %s thanh cong.\n", id);
}

// Khoa/mo khoa san pham
void managementStatus() {
    char temp_id[20];
    int found = 0;
    int action;

    // Nhap ma san pham
    do {
        printf("Nhap ma san pham can thao tac: ");
        fgets(temp_id, sizeof(temp_id), stdin);
        temp_id[strcspn(temp_id, "\n")] = 0;
        if (is_empty(temp_id))
            printf("Khong duoc de trong!\n");
    } while (is_empty(temp_id));

    // Tim san pham
    for (int i = 0; i < materialCount; i++) {
        if (strcmp(materials[i].productId, temp_id) == 0) {
            found = 1;

            printf("1. Khoa san pham\n");
            printf("2. Mo khoa san pham\n");

            char input[10];

            while (1) {
                printf("Lua chon: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0;

                if (is_empty(input)) continue;
                if (strlen(input) != 1 || (input[0] != '1' && input[0] != '2')) {
                    printf("Chi duoc nhap 1 hoac 2!\n");
                    continue;
                }

                action = input[0] - '0';
                break;
            }

            // Xu ly khoa/mo khoa
            if (action == 1) {
                if (materials[i].status == 0)
                    printf("San pham da bi khoa.\n");
                else {
                    materials[i].status = 0;
                    printf("Da khoa san pham %s.\n", materials[i].name);
                }
            } else {
                if (materials[i].status == 1)
                    printf("San pham da dang mo.\n");
                else {
                    materials[i].status = 1;
                    printf("Da mo khoa san pham %s.\n", materials[i].name);
                }
            }
            break;
        }
    }

    if (!found) printf("Khong tim thay san pham!\n");
}

// Tim hang hoa theo ma
void findMaterial() {
    char id[20];
    inputString("Nhap ma hang hoa can tim: ", id, sizeof(id));

    int index = findMaterialById(id);
    if (index == -1) {
        printf("Khong tim thay.\n");
        return;
    }

    Material m = materials[index];

    printf("\n=== KET QUA ===\n");
    printf("ID: %s | Ten: %s | SL: %d | Don vi: %s | Status: %d\n",
           m.productId, m.name, m.qty, m.unit, m.status);
}

// Tim hang hoa theo ten
void findMaterialByName() {
    char name[50];
    inputString("Nhap ten hang hoa can tim: ", name, sizeof(name));

    char lowerInput[50];
    for (int i = 0; i < (int)strlen(name); i++)
        lowerInput[i] = tolower((unsigned char)name[i]);
    lowerInput[strlen(name)] = '\0';

    int found = 0;

    printf("\n=====KET QUA TIM KIEM=====\n");
    printf("%-10s %-20s %-10s %-10s %-6s\n", "Ma", "Ten", "SL", "Don vi", "Status");

    for (int i = 0; i < materialCount; i++) {
        char lowerName[50];
        for (int j = 0; j < (int)strlen(materials[i].name); j++)
            lowerName[j] = tolower((unsigned char)materials[i].name[j]);
        lowerName[strlen(materials[i].name)] = '\0';

        if (strstr(lowerName, lowerInput) != NULL) {
            found = 1;
            printf("%-10s %-20s %-10d %-10s %-6d\n",
                   materials[i].productId,
                   materials[i].name,
                   materials[i].qty,
                   materials[i].unit,
                   materials[i].status);
        }
    }

    if (!found)
        printf("Khong tim thay hang hoa nao phu hop.\n");
}


// Xem danh sach (phan trang)
void listMaterials(int itemPerPage) {
    if (materialCount == 0) {
        printf("Danh sach rong.\n");
        return;
    }

    int totalPages = materialCount / itemPerPage + (materialCount % itemPerPage != 0);
    int page = 1;
    char input[10];

    while (1) {
        int start = (page - 1) * itemPerPage;
        int end = start + itemPerPage;
        if (end > materialCount) end = materialCount;

        printf("\n=== Trang %d / %d ===\n", page, totalPages);
        printf("%-10s %-20s %-10s %-10s %-6s\n",
               "Ma", "Ten", "SL", "Don vi", "Status");

        for (int i = start; i < end; i++) {
            printf("%-10s %-20s %-10d %-10s %-6d\n",
                   materials[i].productId,
                   materials[i].name,
                   materials[i].qty,
                   materials[i].unit,
                   materials[i].status);
        }

        while (1) {
            printf("\nA: Trang sau | S: Trang truoc | D: Thoat\n");
            printf("Lua chon: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = '\0';

            if (is_empty(input)) continue;

            if (strlen(input) != 1) {
                printf("Chi duoc nhap 1 ky tu!\n");
                continue;
            }

            char temp = input[0];

            if (temp == 'A' || temp == 'a') {
                if (page < totalPages) page++;
                else printf("Day la trang cuoi.\n");
                break;
            } else if (temp == 'S' || temp == 's') {
                if (page > 1) page--;
                else printf("Day la trang dau.\n");
                break;
            } else if (temp == 'D' || temp == 'd') {
                return;
            } else {
                printf("Lua chon khong hop le!\n");
            }
        }
    }
}

// Sap xep theo ten hoac so luong
void sortMaterials() {
    if (materialCount == 0) {
        printf("Danh sach hang hoa rong.\n");
        return;
    }

    printf("Chon kieu sap xep:\n");
    printf("1. Ten A-Z\n");
    printf("2. So luong tang dan\n");

    int choice = getNumber("Nhap lua chon", 1, 2);

    // Sap xep bubble sort
    for (int i = 0; i < materialCount - 1; i++) {
        for (int j = i + 1; j < materialCount; j++) {
            int swapFlag = 0;

            if (choice == 1 && strcmp(materials[i].name, materials[j].name) > 0)
                swapFlag = 1;
            if (choice == 2 && materials[i].qty > materials[j].qty)
                swapFlag = 1;

            if (swapFlag) {
                Material temp = materials[i];
                materials[i] = materials[j];
                materials[j] = temp;
            }
        }
    }

    printf("Sap xep thanh cong.\n");
    listMaterials(5);
}

//Tao ma giao dich tu dong 
void generateTransId(char *outId) {
    sprintf(outId, "T%03d", transactionCount + 1);
}

// Ngay hien tai(co the tu nhap)
void getCurrentDate(char *outDate) {
    strcpy(outDate, "2025-11-28");
}

// Thuc hien giao dich nhap/xuat hang
void inOutTransaction() {
    char id[20];
    inputString("Nhap ma hang hoa: ", id, sizeof(id));

    int index = findMaterialById(id);
    if (index == -1) {
        printf("Khong tim thay hang hoa!\n");
        return;
    }

    Material *m = &materials[index];

    // Kiem tra trang thai khoa
    if (m->status == 0) {
        printf("San pham dang bi khoa! Khong the giao dich.\n");
        return;
    }

    printf("1. Nhap hang\n");
    printf("2. Xuat hang\n");

    int opt = getNumber("Nhap lua chon", 1, 2);
    int amount = getPositiveNumber("Nhap so luong");

    if (amount <= 0) {
        printf("So luong phai > 0!\n");
        return;
    }

    Transaction t;
    generateTransId(t.transId);
    strcpy(t.productId, id);
    t.amount = amount;

    if (opt == 1) {
        strcpy(t.type, "IN");
        m->qty += amount;
        printf("Nhap hang thanh cong! (+%d)\n", amount);
    } else {
        if (amount > m->qty) {
            printf("So luong xuat vuot qua ton kho!\n");
            return;
        }
        strcpy(t.type, "OUT");
        m->qty -= amount;
        printf("Xuat hang thanh cong! (-%d)\n", amount);
    }

    getCurrentDate(t.date);
    transactions[transactionCount++] = t;

    printf("==> Giao dich da duoc luu.\n");
}

// Xem lich su giao dich
void historyTransactions() {
    if (transactionCount == 0) {
        printf("Chua co giao dich nao!\n");
        return;
    }

    char id[20];
    inputString("Nhap ma hang hoa can xem lich su (Enter de xem tat ca): ", id, sizeof(id));

    printf("\n=====LICH SU GIAO DICH=====\n");
    printf("%-8s %-8s %-6s %-8s %-12s\n",
           "TransID", "Product", "Type", "Amount", "Date");

    for (int i = 0; i < transactionCount; i++) {
        Transaction *t = &transactions[i];

        // Neu co thi loc ma
        if (!is_empty(id) && strcmp(t->productId, id) != 0)
            continue;

        printf("%-8s %-8s %-6s %-8d %-12s\n",
               t->transId, t->productId, t->type, t->amount, t->date);
    }
}

