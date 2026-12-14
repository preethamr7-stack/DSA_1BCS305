#include <stdio.h>

struct term
{
    int row, col, value;
};

int main()
{
    struct term a[20], b[20];
    int m[10][10], row_terms[10] = {0};
    int start[10], r, c, i, j, n = 0, pos;

    printf("Enter rows and columns: ");
    scanf("%d%d", &r, &c);

    printf("Enter matrix:\n");
    for(i = 0; i < r; i++)
        for(j = 0; j < c; j++)
            scanf("%d", &m[i][j]);

    a[0].row = r;
    a[0].col = c;

    for(i = 0; i < r; i++)
        for(j = 0; j < c; j++)
            if(m[i][j] != 0)
            {
                n++;
                a[n].row = i;
                a[n].col = j;
                a[n].value = m[i][j];
                row_terms[j]++;
            }

    a[0].value = n;

    start[0] = 1;
    for(i = 1; i < c; i++)
        start[i] = start[i-1] + row_terms[i-1];

    printf("\nOriginal Triples:\n");
    for(i = 0; i <= n; i++)
        printf("%d %d %d\n", a[i].row,
               a[i].col, a[i].value);

    printf("\nRow terms: ");
    for(i = 0; i < c; i++)
        printf("%d ", row_terms[i]);

    printf("\nStarting positions: ");
    for(i = 0; i < c; i++)
        printf("%d ", start[i]);

    b[0].row = c;
    b[0].col = r;
    b[0].value = n;

    for(i = 1; i <= n; i++)
    {
        j = a[i].col;
        pos = start[j]++;
        b[pos].row = a[i].col;
        b[pos].col = a[i].row;
        b[pos].value = a[i].value;
    }

    printf("\n\nTransposed Triples:\n");
    for(i = 0; i <= n; i++)
        printf("%d %d %d\n", b[i].row,
               b[i].col, b[i].value);

    return 0;
}
