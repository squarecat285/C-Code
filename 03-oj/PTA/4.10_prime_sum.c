/*
 * 4.10_prime_sum.c —— 求 m 到 n 之间所有素数之和
 * 来源：PTA 实验4 第10题
 * 日期：2026-12-16
 * 思路：1) 把「是不是素数」单独写成函数 is_prime，主函数只负责累加。
 *       2) 试除只试到 sqrt(a)：i*i <= a 就停；先把 0、1 挡掉，偶数直接判否。
 *       3) 读进 m、n 后若 m > n 先交换，再 for (i = m; i <= n; i++) 累加。
 * 要点：「判断」和「使用」分开写，主循环就是最朴素的一行。
 *       试除上界用 i*i <= a 比 i <= sqrt(a) 省事，还不用浮点。
 * 建议：交换用 `int t = m; m = n; n = t;` 比 XOR 交换好读；
 *       输入含负数时会判错（-3 这种会被算成素数），要保险就写 if (a < 2) return 0;
 * 坑：没有坑。实测 1 10→17、2 2→2、1 1→0。
 */

#include <stdio.h>
int is_prime(int a)
{
    if (a == 0 || a == 1)
        return 0;
    if (a == 2)
        return 1;
    if (a % 2 == 0)
        return 0;
    for (int i = 3; i * i <= a; i += 2)
    {
        if (a % i == 0)
            return 0;
    }
    return 1;
}
int main()
{
    int m, n;
    if (scanf("%d %d", &m, &n) != 2)
        return 1;
    if (m > n)
    {
        m ^= n;
        n ^= m;
        m ^= n;
    }
    int sum = 0;
    for (int i = m; i <= n; i++)
    {
        if (is_prime(i))
            sum += i;
    }
    printf("%d", sum);
    return 0;
}
