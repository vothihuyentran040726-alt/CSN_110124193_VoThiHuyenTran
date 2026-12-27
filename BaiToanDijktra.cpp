#include <stdio.h>
#include <stdlib.h>

#define MAX 100         
#define INF 9999999  

int canhnoi[MAX][MAX];    
int dist[MAX];          
int dacodinh[MAX];       
int trace[MAX];      
int n;                 
int s;             
int co_canh_am = 0;     

void nhapdulieu() {
    int i, j;
    co_canh_am = 0;

    do {
        printf("Nhap so dinh cua do thi (1 - %d): ", MAX);
        if (scanf("%d", &n) != 1) {
            printf("Du lieu nhap khong phai la so hop le!\n");
            exit(1);
        }
        if (n <= 0 || n > MAX) {
            printf("So dinh khong hop le! Vui long nhap lai.\n");
        }
    } while (n <= 0 || n > MAX);

    printf("Nhap ma tran trong so (%d x %d)\n", n, n);
    printf("(Quy uoc: nhap %d neu khong co canh noi truc tiep giua hai dinh khac nhau):\n", INF);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (scanf("%d", &canhnoi[i][j]) != 1) {
                printf("Du lieu nhap khong phai la so hop le!\n");
                exit(1);
            }
            if (i == j) {
                canhnoi[i][j] = 0;
            } else if (canhnoi[i][j] < 0) {
                co_canh_am = 1;
            }
        }
    }

    do {
        printf("Nhap dinh xuat phat s (tu 0 den %d): ", n - 1);
        if (scanf("%d", &s) != 1) {
            printf("Du lieu nhap khong phai la so hop le!\n");
            exit(1);
        }
        if (s < 0 || s >= n) {
            printf("Dinh xuat phat khong hop le! Vui long nhap lai.\n");
        }
    } while (s < 0 || s >= n);
}

void dijkstra() {
    int i, buoc, u, v, min_dist;


    for (i = 0; i < n; i++) {
        dist[i] = INF;
        dacodinh[i] = 0;
        trace[i] = -1;
    }
    dist[s] = 0;

 
    for (buoc = 0; buoc < n; buoc++) {
        u = -1;
        min_dist = INF;


        for (i = 0; i < n; i++) {
            if (dacodinh[i] == 0 && dist[i] < min_dist) {
                min_dist = dist[i];
                u = i;
            }
        }


        if (u == -1) {
            break;
        }

   
        dacodinh[u] = 1;

    
        for (v = 0; v < n; v++) {
            if (dacodinh[v] == 0 && canhnoi[u][v] != INF) {
                if (dist[u] + canhnoi[u][v] < dist[v]) {
                    dist[v] = dist[u] + canhnoi[u][v];
                    trace[v] = u;
                }
            }
        }
    }
}

void induongdi(int dich) {
    int duongdi[MAX];
    int dem = 0;
    int cur = dich;
    int i;

    while (cur != -1 && dem < n) {
        duongdi[dem] = cur;
        dem++;
        cur = trace[cur];
    }

    for (i = dem - 1; i >= 0; i--) {
        printf("%d", duongdi[i]);
        if (i > 0) {
            printf(" -> ");
        }
    }
}

void inketqua() {
    int i;

    if (co_canh_am == 1) {
        printf("\n[CANH BAO] Do thi co chua canh trong so am!\n");
        printf("Thuat toan Dijkstra chi dam bao ket qua chinh xac voi trong so khong am.\n");
    }

    printf("\nKet qua tim duong di ngan nhat tu dinh nguon %d:\n", s);
    for (i = 0; i < n; i++) {
        printf("  Dinh %d -> Dinh %d: ", s, i);
        if (dist[i] == INF) {
            printf("Khong co duong di\n");
        } else {
            printf("Khoang cach = %d | Lo trinh: ", dist[i]);
            induongdi(i);
            printf("\n");
        }
    }
}

int main() {
    nhapdulieu();
    dijkstra();
    inketqua();
    return 0;
}

