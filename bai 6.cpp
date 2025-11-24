#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void timKiemStudent(struct Student students[], int n, char *ten) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].name, ten) == 0) {
            printf("\nHoc sinh tim thay:\n");
            printf("Ten: %s\n", students[i].name);
            printf("Tuoi: %d\n", students[i].age);
            printf("Diem trung binh: %.2f\n", students[i].grade);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Khong tim thay hoc sinh co ten %s.\n", ten);
    }
}

int main() {
    struct Student students[5];

    for (int i = 0; i < 5; i++) {
        printf("Nhap thong tin hoc sinh %d:\n", i + 1);

        printf("Nhap ten: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = '\0';

        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);

        printf("Nhap diem trung binh: ");
        scanf("%f", &students[i].grade);

        getchar();
        printf("\n");
    }

    char tenCanTim[50];
    printf("Nhap ten hoc sinh can tim: ");
    fgets(tenCanTim, sizeof(tenCanTim), stdin);
    tenCanTim[strcspn(tenCanTim, "\n")] = '\0';

    timKiemStudent(students, 5, tenCanTim);

    return 0;
}
