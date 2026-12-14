#include <stdio.h>

struct poly
{
    int degree;
    int c[10];
};

struct poly add(struct poly a, struct poly b)
{
    struct poly s;
    int i, d = a.degree > b.degree ? a.degree : b.degree;

    s.degree = d;

    for(i = 0; i <= d; i++)
        s.c[i] = 0;

    for(i = 0; i <= a.degree; i++)
        s.c[d-a.degree+i] += a.c[i];

    for(i = 0; i <= b.degree; i++)
        s.c[d-b.degree+i] += b.c[i];

    return s;
}

void display(struct poly p)
{
    int i, e;

    for(i = 0; i <= p.degree; i++)
    {
        e = p.degree - i;

        if(p.c[i] != 0)
        {
            if(i > 0 && p.c[i] > 0)
                printf(" + ");

            if(e == 0)
                printf("%d", p.c[i]);
            else if(e == 1)
                printf("%dx", p.c[i]);
            else
                printf("%dx^%d", p.c[i], e);
        }
    }
}

int main()
{
    struct poly a, b, s;
    int i;

    printf("Enter degree of A: ");
    scanf("%d", &a.degree);

    printf("Enter coefficients of A: ");
    for(i = 0; i <= a.degree; i++)
        scanf("%d", &a.c[i]);

    printf("Enter degree of B: ");
    scanf("%d", &b.degree);

    printf("Enter coefficients of B: ");
    for(i = 0; i <= b.degree; i++)
        scanf("%d", &b.c[i]);

    s = add(a, b);

    printf("Sum = ");
    display(s);

    return 0;
}
