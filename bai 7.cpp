#include <stdio.h>
#include <string.h>

struct Book {
    char maSach[20];
    char tenSach[50];
    char tacGia[50];
    float giaTien;
    char theLoai[30];
};

void nhapSach(struct Book *b) {
    getchar();
    printf("Nhap ma sach: ");
    fgets(b->maSach, sizeof(b->maSach), stdin);
    b->maSach[strcspn(b->maSach, "\n")] = '\0';

    printf("Nhap ten sach: ");
    fgets(b->tenSach, sizeof(b->tenSach), stdin);
    b->tenSach[strcspn(b->tenSach, "\n")] = '\0';

    printf("Nhap tac gia: ");
    fgets(b->tacGia, sizeof(b->tacGia), stdin);
    b->tacGia[strcspn(b->tacGia, "\n")] = '\0';

    printf("Nhap gia tien: ");
    scanf("%f", &b->giaTien);
    getchar();

    printf("Nhap the loai: ");
    fgets(b->theLoai, sizeof(b->theLoai), stdin);
    b->theLoai[strcspn(b->theLoai, "\n")] = '\0';
}

void hienThiSach(struct Book books[], int count) {
    printf("\n===== DANH SACH SACH =====\n");
    for (int i = 0; i < count; i++) {
        printf("\nSach %d:\n", i + 1);
        printf("Ma sach: %s\n", books[i].maSach);
        printf("Ten sach: %s\n", books[i].tenSach);
        printf("Tac gia: %s\n", books[i].tacGia);
        printf("Gia tien: %.2f\n", books[i].giaTien);
        printf("The loai: %s\n", books[i].theLoai);
    }
}

void themSach(struct Book books[], int *count) {
    int pos;
    printf("Nhap vi tri muon them (0 den %d): ", *count);
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos > *count) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *count; i > pos; i--) {
        books[i] = books[i - 1];
    }

    struct Book newBook;
    nhapSach(&newBook);
    books[pos] = newBook;
    (*count)++;
    printf("Da them sach thanh cong!\n");
}

void xoaSach(struct Book books[], int *count) {
    char ma[20];
    getchar();
    printf("Nhap ma sach can xoa: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp(books[i].maSach, ma) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay sach co ma %s\n", ma);
    } else {
        for (int i = found; i < (*count) - 1; i++) {
            books[i] = books[i + 1];
        }
        (*count)--;
        printf("Da xoa sach thanh cong!\n");
    }
}

void capNhatSach(struct Book books[], int count) {
    char ma[20];
    getchar();
    printf("Nhap ma sach can cap nhat: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(books[i].maSach, ma) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay sach co ma %s\n", ma);
    } else {
        printf("Nhap thong tin moi cho sach:\n");
        nhapSach(&books[found]);
        printf("Da cap nhat sach thanh cong!\n");
    }
}

void sapXepSach(struct Book books[], int count) {
    int choice;
    printf("Sap xep theo gia:\n1. Tang dan\n2. Giam dan\nLua chon: ");
    scanf("%d", &choice);

    struct Book temp;
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if ((choice == 1 && books[i].giaTien > books[j].giaTien) ||
                (choice == 2 && books[i].giaTien < books[j].giaTien)) {
                temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }
    printf("Da sap xep xong!\n");
}
void timKiemSach(struct Book books[], int count) {
    char ten[50];
    getchar();
    printf("Nhap ten sach can tim: ");
    fgets(ten, sizeof(ten), stdin);
    ten[strcspn(ten, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(books[i].tenSach, ten) != NULL) {
            printf("\nSach tim thay:\n");
            printf("Ma sach: %s\n", books[i].maSach);
            printf("Ten sach: %s\n", books[i].tenSach);
            printf("Tac gia: %s\n", books[i].tacGia);
            printf("Gia tien: %.2f\n", books[i].giaTien);
            printf("The loai: %s\n", books[i].theLoai);
            found = 1;
        }
    }
    if (!found) {
        printf("Khong tim thay sach.\n");
    }
}

int main() {
    struct Book books[100];
    int count = 0;
    int choice;

    do {
        printf("\n===== MENU QUAN LY SACH =====\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi danh sach sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin sach theo ma sach\n");
        printf("6. Sap xep sach theo gia (tang/giam)\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Nhap so luong sach: ");
                scanf("%d", &count);
                getchar();
                for (int i = 0; i < count; i++) {
                    printf("\nNhap thong tin sach %d:\n", i + 1);
                    nhapSach(&books[i]);
                }
                break;
            case 2:
                hienThiSach(books, count);
                break;
            case 3:
                themSach(books, &count);
                break;
            case 4:
                xoaSach(books, &count);
                break;
            case 5:
                capNhatSach(books, count);
                break;
            case 6:
                sapXepSach(books, count);
                break;
            case 7:
                timKiemSach(books, count);
                break;
            case 8:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}
