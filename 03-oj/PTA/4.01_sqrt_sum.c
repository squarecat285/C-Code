/*
 * 4.01_sqrt_sum.c —— 求 1 + √2 + √3 + … + √N，保留两位小数
 * 来源：PTA 实验4 第1题
 * 日期：2026-12-14
 * 思路：1) 「从 1 加到 N」就是一次计数循环，i 从 1 走到 N。
 *       2) 每一项是 √i，用 sqrt(i)。但累加变量必须是 double：
 *          写成 int 的话每项都被截成 1，加出来的是 N，不是这个和。
 *       3) 结果要两位小数，用 %.2f。
 * 要点：int 和 double 混着算，只要有一边是 double，整条式子就按 double 走；
 *       sqrt(i) 里的 int 会自动转成 double，不用强转。
 * 建议：N 很大时 double 的累加误差会慢慢放大。这题规模小不用管，但要知道有这回事。
 */

#include <stdio.h>
#include <math.h>
int main()
{
    int N;
    if (scanf("%d", &N) != 1)
        return 1;
    double sum = 0;
    for (int i = 1; i <= N; i++)
    {
        double temp = sqrt(i);
        sum += temp;
    }
    printf("sum = %.2f\n", sum);
    return 0;
}
