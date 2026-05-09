#include <stdio.h>

#define MAX_N 100
#define MAX_M 100

int mat[MAX_N][MAX_M];
int N, M;

int main() {
    scanf("%d %d", &N, &M);
    
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            scanf("%d", &mat[i][j]);

    return 0;
}