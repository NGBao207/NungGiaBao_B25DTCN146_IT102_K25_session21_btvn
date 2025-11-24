#include <stdio.h>
#include <string.h>

struct Product {
    char maSP[20];
    char tenSP[50];
    float giaNhap;
    float giaBan;
    int soLuong;
};

void nhapProduct(struct Product *p) {
    getchar();
    printf("Nhap ma san pham: ");
    fgets(p->maSP, sizeof(p->maSP), stdin);
    p->maSP[strcspn(p->maSP, "\n")] = '\0';

    printf("Nhap ten san pham: ");
    fgets(p->tenSP, sizeof(p->tenSP), stdin);
    p->tenSP[strcspn(p->tenSP, "\n")] = '\0';

    printf("Nhap gia nhap: ");
    scanf("%f", &p->giaNhap);
    getchar();

    printf("Nhap gia ban: ");
    scanf("%f", &p->giaBan);
    getchar();

    printf("Nhap so luong: ");
    scanf("%d", &p->soLuong);
    getchar();
}

void hienThiProducts(struct Product products[], int count) {
    printf("\n===== DANH SACH SAN PHAM =====\n");
    for (int i = 0; i < count; i++) {
        printf("\nSan pham %d:\n", i + 1);
        printf("Ma SP: %s\n", products[i].maSP);
        printf("Ten SP: %s\n", products[i].tenSP);
        printf("Gia nhap: %.2f\n", products[i].giaNhap);
        printf("Gia ban: %.2f\n", products[i].giaBan);
        printf("So luong: %d\n", products[i].soLuong);
    }
}

void nhapSanPham(struct Product products[], int *count, float *doanhThu) {
    struct Product p;
    nhapProduct(&p);

    for (int i = 0; i < *count; i++) {
        if (strcmp(products[i].maSP, p.maSP) == 0) {
            products[i].soLuong += p.soLuong;
            *doanhThu -= p.soLuong * p.giaNhap;
            printf("San pham da ton tai, tang so luong len.\n");
            return;
        }
    }

    products[*count] = p;
    (*count)++;
    *doanhThu -= p.soLuong * p.giaNhap;
    printf("Da them san pham moi.\n");
}

void capNhatSanPham(struct Product products[], int count) {
    char ma[20];
    getchar();
    printf("Nhap ma san pham can cap nhat: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].maSP, ma) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay san pham.\n");
    } else {
        printf("Nhap thong tin moi cho san pham:\n");
        nhapProduct(&products[found]);
        printf("Da cap nhat san pham.\n");
    }
}

void sapXepSanPham(struct Product products[], int count) {
    int choice;
    printf("Sap xep theo gia ban:\n1. Tang dan\n2. Giam dan\nLua chon: ");
    scanf("%d", &choice);

    struct Product temp;
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if ((choice == 1 && products[i].giaBan > products[j].giaBan) ||
                (choice == 2 && products[i].giaBan < products[j].giaBan)) {
                temp = products[i];
                products[i] = products[j];
                products[j] = temp;
            }
        }
    }
    printf("Da sap xep xong!\n");
}

void timKiemSanPham(struct Product products[], int count) {
    char ten[50];
    getchar();
    printf("Nhap ten san pham can tim: ");
    fgets(ten, sizeof(ten), stdin);
    ten[strcspn(ten, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(products[i].tenSP, ten) != NULL) {
            printf("\nSan pham tim thay:\n");
            printf("Ma SP: %s\n", products[i].maSP);
            printf("Ten SP: %s\n", products[i].tenSP);
            printf("Gia nhap: %.2f\n", products[i].giaNhap);
            printf("Gia ban: %.2f\n", products[i].giaBan);
            printf("So luong: %d\n", products[i].soLuong);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay san pham.\n");
}

void banSanPham(struct Product products[], int count, float *doanhThu) {
    char ma[20];
    int soLuongBan;
    getchar();
    printf("Nhap ma san pham can ban: ");
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].maSP, ma) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay san pham.\n");
        return;
    }

    if (products[found].soLuong == 0) {
        printf("Het hang!\n");
        return;
    }

    printf("Nhap so luong can ban: ");
    scanf("%d", &soLuongBan);

    if (soLuongBan > products[found].soLuong) {
        printf("Khong con du hang.\n");
        return;
    }

    products[found].soLuong -= soLuongBan;
    *doanhThu += soLuongBan * products[found].giaBan;
    printf("Ban san pham thanh cong!\n");
}

int main() {
    struct Product products[100];
    int count = 0;
    float doanhThu = 0;
    int choice;

    do {
        printf("\n===== MENU QUAN LY SAN PHAM =====\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia ban (tang/giam)\n");
        printf("6. Tim kiem san pham theo ten\n");
        printf("7. Ban san pham\n");
        printf("8. Hien thi doanh thu\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: {
                printf("Nhap so luong san pham: ");
                scanf("%d", &count);
                getchar();
                for (int i = 0; i < count; i++) {
                    printf("\nNhap thong tin san pham %d:\n", i + 1);
                    nhapProduct(&products[i]);
                    doanhThu -= products[i].soLuong * products[i].giaNhap;
                }
                break;
            }
            case 2:
                hienThiProducts(products, count);
                break;
            case 3:
                nhapSanPham(products, &count, &doanhThu);
                break;
            case 4:
                capNhatSanPham(products, count);
                break;
            case 5:
                sapXepSanPham(products, count);
                break;
            case 6:
                timKiemSanPham(products, count);
                break;
            case 7:
                banSanPham(products, count, &doanhThu);
                break;
            case 8:
                printf("Doanh thu hien tai: %.2f\n", doanhThu);
                break;
            case 9:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 9);

    return 0;
}
