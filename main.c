#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct
{
    size_t n;
    uint32_t *arr;
} BigInt_t;

BigInt_t create_big_int(size_t n)
{
    return (BigInt_t){n, calloc(n, sizeof(uint32_t))};
}

void free_big_int(BigInt_t num)
{
    free(num.arr);
}

void print_big_int(BigInt_t num)
{
    for (int64_t i = num.n - 1; i >= 0; i--)
        printf("%08lx", num.arr[i]);
    printf("\n");
}

void add_with_carry(BigInt_t num, size_t i, uint32_t val)
{
    for (; val && i < num.n; i++)
    {
        uint64_t sum = (uint64_t)num.arr[i] + val;
        uint32_t lo = (uint32_t)sum;
        uint32_t hi = (uint32_t)(sum >> 32);

        num.arr[i] = lo;
        val = hi;
    }
}

BigInt_t mult_big_int(BigInt_t a, BigInt_t b)
{
    BigInt_t c = create_big_int(a.n + b.n);

    if (c.n == 0)
        return c;

    for (size_t i = 0; i < a.n; i++)
    {
        for (size_t j = 0; j < b.n; j++)
        {
            uint64_t prod = (uint64_t)a.arr[i] * b.arr[j];
            uint32_t lo = (uint32_t)prod;
            uint32_t hi = (uint32_t)(prod >> 32);

            add_with_carry(c, i + j, lo);
            add_with_carry(c, i + j + 1, hi);
        }
    }

    ssize_t i = c.n - 1;

    for (; i >= 0 && c.arr[i] == 0; i--)
        ;

    size_t n = (size_t)fmax(i + 1, 1);

    uint32_t *arr = realloc(c.arr, n * sizeof(uint32_t));

    if (arr != NULL)
    {
        c.n = n;
        c.arr = arr;
    }

    return c;
}

BigInt_t mult_10(BigInt_t num)
{
    BigInt_t factor = create_big_int(1);
    factor.arr[0] = 10;
    BigInt_t prod = mult_big_int(num, factor);
    free_big_int(factor);
    return prod;
}

BigInt_t parse_big_int(char *s)
{
    BigInt_t num = create_big_int((size_t)ceil(strlen(s) * log2((float)10) / 32));
    BigInt_t temp;

    for (size_t i = 0; s[i] != '\0'; i++)
    {
        temp = mult_10(num);
        add_with_carry(temp, 0, (s[i] - '0'));
        free_big_int(num);
        num = temp;
    }

    return num;
}

int main(void)
{
    char *s = "3141592653589793238462643383279502884197169399375105820974944592";
    char *t = "2718281828459045235360287471352662497757247093699959574966967627";

    BigInt_t a = parse_big_int(s);
    BigInt_t b = parse_big_int(t);
    BigInt_t c = mult_big_int(a, b);

    printf("Hello Doctor\n");
    print_big_int(a);
    print_big_int(b);
    print_big_int(c);

    free_big_int(a);
    free_big_int(b);
    free_big_int(c);

    return 0;
}
