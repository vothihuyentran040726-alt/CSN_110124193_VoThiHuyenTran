#include <stdio.h>
#include <stdlib.h>

#define MAX 100             

int c[MAX]; 
int x[MAX];
int n; 
int M; 
int sotienconlai; 
int tongsoto;   

void nhapdulieu() {
    int i;
    
    do {
        printf("Nhap so luong loai menh gia: ");
        if (scanf("%d", &n) != 1) {
            printf("Du lieu nhap khong phai la so hop le!\n");
            exit(1);
        }
        if (n <= 0 || n > MAX) {
            printf(" So luong menh gia khong hop le! Vui long nhap lai\n");
        }
    } while (n <= 0 || n > MAX);

    printf("Nhap gia tri cua %d menh gia tien:\n", n);
    for (i = 0; i < n; i++) {
        do {
            printf(" Menh gia thu %d: ", i + 1);
            if (scanf("%d", &c[i]) != 1) {
                printf("Du lieu nhap khong phai la so hop le!\n");
                exit(1);
            }
            if (c[i] <= 0) {
                printf(" Menh gia phai lon hon 0! Vui long nhap lai\n");
            }
        } while (c[i] <= 0);
    }

    do {
        printf("Nhap so tien can doi M: ");
        if (scanf("%d", &M) != 1) {
            printf("Du lieu nhap khong phai la so hop le!\n");
            exit(1);
        }
        if (M <= 0) {
            printf(" So tien can doi phai lon hon 0! Vui long nhap lai \n");
        }
    } while (M <= 0);
}

void sapxepgiamdan(int a[], int k) {
    int i, j, tam;
    for (i = 0; i < k - 1; i++) {
        for (j = i + 1; j < k; j++) {
            if (a[i] < a[j]) {
                tam = a[i];
                a[i] = a[j];
                a[j] = tam;
            }
        }
    }
}

int doitien() {
    sapxepgiamdan(c, n);
    sotienconlai = M;
    tongsoto = 0;
    for (int i = 0; i < n; i++) {
        x[i] = 0;
    }

    int i = 0;
    while (i < n && sotienconlai > 0) {
        if (c[i] <= sotienconlai) {
            x[i] = sotienconlai / c[i];     
            sotienconlai = sotienconlai % c[i]; 
            tongsoto = tongsoto + x[i];  
        }
        i++;
    }


    if (sotienconlai == 0) {
        return tongsoto;
    } else {
        return -1;
    }
}

void inketquadoitien(int ketqua) {
    
    printf("Tap menh gia sau khi sap xep giam dan: { ");
    for (int i = 0; i < n; i++) {
  	  printf("%d", c[i]);
  		if (i < n - 1) {
   	     printf(", ");  } 
		else {
        printf(" }\n");}
    }
    printf("So tien can doi la %d\n\n", M);

    if (ketqua != -1) {
        printf(" Doi tien thanh cong\n");
        printf(" Cac menh gia tien duoc chon la:\n");
        for (int i = 0; i < n; i++) {
            if (x[i] > 0) {
                printf("    Menh gia %d : %d to (Thanh tien: %d)\n", 
                       c[i], x[i], c[i] * x[i]);
            }
        }
        printf("Tong so to tien su dung: %d to.\n", tongsoto);
    } else {
        printf(" Doi tien that bai (Khong the doi het so tien M = %d)!\n", M);
        printf(" Cac to tien da lay tam thoi:\n");
        for (int i = 0; i < n; i++) {
            if (x[i] > 0) {
                printf("  Menh gia %d : %d to\n", c[i], x[i]);
            }
        }
        printf(" -> So tien con du khong doi duoc: %d\n", sotienconlai);
    }
}

int main() {
    int ketqua;

    nhapdulieu();
    ketqua = doitien();
    inketquadoitien(ketqua);

    return 0;
}

