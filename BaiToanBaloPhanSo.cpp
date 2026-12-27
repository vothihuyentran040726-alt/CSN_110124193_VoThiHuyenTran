#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef struct {
    int ma;     
    float trongluong; 
    float giatri;
    float dongia;   
    float tilechon;   
} DoVat;

DoVat ds_vat[MAX];
int n;
float W;
float succhuaconlai;
float tonggiatri;

void nhapdulieu() {
    int i;

    do {
        printf("Nhap so luong vat pham : ");
        if (scanf("%d", &n) != 1) {
            printf("Du lieu nhap khong phai la so hop le!\n");
            exit(1);
        }
        if (n <= 0 || n > MAX) {
            printf("So luong vat pham khong hop le! Vui long nhap lai.\n");
        }
    } while (n <= 0 || n > MAX);

    do {
        printf("Nhap suc chua toi da cua balo: ");
        if (scanf("%f", &W) != 1) {
            printf("Du lieu nhap khong phai la so hop le!\n");
            exit(1);
        }
        if (W <= 0) {
            printf("Suc chua balo phai lon hon 0! Vui long nhap lai.\n");
        }
    } while (W <= 0);

    printf("Nhap thong tin cho %d vat pham:\n", n);
    for (i = 0; i < n; i++) {
        ds_vat[i].ma = i + 1;
        printf("Vat pham thu %d\n", ds_vat[i].ma);
        do {
            printf("Trong luong w[%d]: ", ds_vat[i].ma);
            if (scanf("%f", &ds_vat[i].trongluong) != 1) {
                printf("Du lieu nhap khong phai la so hop le!\n");
                exit(1);
            }
            if (ds_vat[i].trongluong <= 0) {
                printf("Trong luong phai lon hon 0! Vui long nhap lai.\n");
            }
        } while (ds_vat[i].trongluong <= 0);

        do {
            printf("Gia tri v[%d]: ", ds_vat[i].ma);
            if (scanf("%f", &ds_vat[i].giatri) != 1) {
                printf("Du lieu nhap khong phai la so hop le!\n");
                exit(1);
            }
            if (ds_vat[i].giatri <= 0) {
                printf("Gia tri phai lon hon 0! Vui long nhap lai.\n");
            }
        } while (ds_vat[i].giatri <= 0);

        ds_vat[i].dongia = ds_vat[i].giatri / ds_vat[i].trongluong;
        ds_vat[i].tilechon = 0.0;
    }
}

void sapxepgiamdan(DoVat a[], int k) {
    int i, j;
    DoVat tam;
    for (i = 0; i < k - 1; i++) {
        for (j = i + 1; j < k; j++) {
            if (a[i].dongia < a[j].dongia) {
                tam = a[i];
                a[i] = a[j];
                a[j] = tam;
            }
        }
    }
}

float balophanso() {
    int i;
    sapxepgiamdan(ds_vat, n);

    succhuaconlai = W;
    tonggiatri = 0.0;
    for (i = 0; i < n; i++) {
        ds_vat[i].tilechon = 0.0;
    }

    i = 0;
    while (i < n && succhuaconlai > 0) {
        if (ds_vat[i].trongluong <= succhuaconlai) {
            ds_vat[i].tilechon = 1.0;
            tonggiatri = tonggiatri + ds_vat[i].giatri;
            succhuaconlai = succhuaconlai - ds_vat[i].trongluong;
        } else {
            ds_vat[i].tilechon = succhuaconlai / ds_vat[i].trongluong;
            tonggiatri = tonggiatri + ds_vat[i].giatri * ds_vat[i].tilechon;
            succhuaconlai = 0.0;
        }
        i++;
    }
    return tonggiatri;
}

void inketquabalo(float ketqua) {
    int i;
    float tongtrongluong = 0.0;
    float tl_lay, gt_lay;

    printf("\nDanh sach vat pham sau khi sap xep theo don gia giam dan:\n");
    printf("%s %s %s %s\n", "Vat", "Trong luong", "Gia tri", "Don gia");
    for (i = 0; i < n; i++) {
        printf("Vat %d %.2f %.2f %.2f\n",
               ds_vat[i].ma, ds_vat[i].trongluong, ds_vat[i].giatri, ds_vat[i].dongia);
    }

    printf("\nSuc chua toi da cua balo: %.2f\n", W);
    printf("Phuong an lua chon vat pham toi uu:\n");
    for (i = 0; i < n; i++) {
        if (ds_vat[i].tilechon > 0) {
            tl_lay = ds_vat[i].trongluong * ds_vat[i].tilechon;
            gt_lay = ds_vat[i].giatri * ds_vat[i].tilechon;
            tongtrongluong = tongtrongluong + tl_lay;
            printf("  Vat %d: lay %.2f (%.2f%%) -> Trong luong lay: %.2f, Gia tri thu duoc: %.2f\n",
                   ds_vat[i].ma, ds_vat[i].tilechon, ds_vat[i].tilechon * 100.0, tl_lay, gt_lay);
        }
    }
    printf("Tong trong luong da su dung: %.2f / %.2f (Con du: %.2f)\n",
           tongtrongluong, W, succhuaconlai);
    printf("Tong gia tri lon nhat thu duoc: %.2f\n", ketqua);
}

int main() {
    float ketqua;
    nhapdulieu();
    ketqua = balophanso();
    inketquabalo(ketqua);
    return 0;
}

