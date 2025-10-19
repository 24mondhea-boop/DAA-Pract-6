#include <stdio.h>
#include <float.h>


#define MAX 20


int main() {
    int n, i, j, k, l;
    float p[MAX], q[MAX], w[MAX][MAX], c[MAX][MAX], r[MAX][MAX];
    int keys[MAX];


    printf("Enter number of book IDs (n): ");
    scanf("%d", &n);


    printf("Enter sorted book IDs:\n", n);
    for(i = 1; i <= n; i++)
        scanf("%d", &keys[i]);


    printf("Enter %d probabilities for successful searches (p[i]):\n", n);
    for(i = 1; i <= n; i++)
        scanf("%f", &p[i]);


    printf("Enter %d probabilities for unsuccessful searches (q[i]):\n", n + 1);
    for(i = 0; i <= n; i++)
        scanf("%f", &q[i]);


    for(i = 0; i <= n; i++) {
        w[i][i] = q[i];
        c[i][i] = 0;
        r[i][i] = 0;
    }


    for(l = 1; l <= n; l++) {
        for(i = 0; i <= n - l; i++) {
            j = i + l;
            w[i][j] = w[i][j-1] + p[j] + q[j];
            float min = FLT_MAX;
            int min_k = 0;
            for(k = i + 1; k <= j; k++) {
                float val = c[i][k-1] + c[k][j];
                if(val < min) {
                    min = val;
                    min_k = k;
                }
            }
            c[i][j] = w[i][j] + min;
            r[i][j] = min_k;
        }
    }


    printf("\nMinimum expected cost of OBST: %.4f\n", c[0][n]);
    return 0;
}
