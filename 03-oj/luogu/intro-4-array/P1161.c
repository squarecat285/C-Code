#include <stdio.h>
#include <stdbool.h>
bool light[2000005];

int main()
{
    int n;
    if (scanf("%d", &n) != 1)
        return 1;
    for (int i = 0; i < n; i++)
    {
        int a_int, a_dec, t;
        if (scanf("%d.%d %d", &a_int, &a_dec, &t) != 3)
            return 1;
        long long a = (long long)a_int * 1000000 + a_dec;
        for (int j = 1; j <= t; j++)
        {
            long long id = (j * a) / 1000000;
            light[id] = !light[id];
        }
    }
    for (int i = 1; i <= 2000000; i++)
    {
        if (light[i] == true)
        {
            printf("%d", i);
            break;
        }
    }
    return 0;
}
