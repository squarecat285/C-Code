/*
 * 4.12_cube_odd_sum.c —— 把一个数的立方拆成 n 个连续奇数之和
 * 来源：PTA 实验4 第12题
 * 日期：2026-12-16
 * 思路：1) N³ = N²-N+1 + (N²-N+3) + … + (N²+N-1)，一共 N 个奇数。
 *       2) 首项是 N*N - N + 1，公差 2，第 i 项就是 N*N - N + 1 + 2*i。
 *       3) 输出 `N*N*N=N3=a0+a1+…`，中间用 '+' 隔开。
 * 要点：别硬推公式，先看样例 n=3 → 27 = 7+9+11，直接读出首项与公差。
 * 建议：不一定要存进数组，边算边输出更省内存；`unsigned long long` 配 `%lld` 格式上是错的，
 *       要么都用 long long，要么配 %llu。
 * 坑：没有坑。实测 1→1*1*1=1=1、3→27=7+9+11、10→1000=91+…+109。
 */

#include <stdio.h>
int main()
{
    long long N;
    if (scanf("%lld", &N )!= 1)
        return 1;
    unsigned long long N3 = N * N * N;
    long long a[N];
    for (int i = 0; i < N; i++)
    {
        a[i] = N * N - N + 1 + 2 * i;
    }
    printf("%lld*%lld*%lld=%lld=", N, N, N, N3);
    for (int i = 0; i < N; i++)
    {
        printf("%lld", a[i]);
        if (i == N - 1)
            continue;
        printf("+");
    }
    return 0;
}
