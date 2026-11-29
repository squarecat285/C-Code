/*
 * P1614_sliding_window_min.c —— 爱与愁的心痛：求连续 m 个数之和的最小值
 * 来源：洛谷 P1614
 * 题目：https://www.luogu.com.cn/problem/P1614
 * 日期：2026-11-29
 * 思路：1) 朴素做法是每个窗口都把 m 个数重加一遍，O(n·m)，n、m 最多 3000 也就 9×10^6 次，
 *          其实能过，但没必要；
 *       2) 相邻两个窗口只差「走掉一个、进来一个」，所以新和 = 旧和 - a[左端] + a[右端]；
 *       3) 于是只要先算出第一个窗口的和，之后一路往右滑，整体 O(n)；
 *       4) 最小值边滑边更新，初值就取第一个窗口的和。
 * 要点：左端 i 从 1 开始、右端 j 从 m + 1 开始，两个一起加；
 *       数组开 3005 是因为 n ≤ 3000 且用 1 起始下标（a[3000] 是最大会用到的一格）。
 * 坑：第一版把 m == 0 当成非法输入 `return 1`，但题目约束写的是 0 ≤ m ≤ n —— m 可以为 0。
 *     洛谷判「程序返回值非 0」= Runtime Error，所以第 9 个点 0ms/0B 就是这个原因。
 *     正确做法是输出 0（连续 0 个数的和），因为 a_i ≥ 1，任何真实窗口的和都 ≥ 1。
 *     另外 9 个点全 AC，因为那些点的 m 都 ≥ 1，正好绕过了这段判断 —— 边界数据常常只有一个点。
 * 建议：想再短一点可以改用前缀和 pre[i] = pre[i-1] + a[i]，
 *       窗口和就是 pre[j] - pre[i-1]，同样是 O(n)，但不用维护 sum 的加减。
 */
#include <stdio.h>
int main()
{
    int n, m;
    if (scanf("%d %d", &n, &m) != 2)
        return 1;
    if (m == 0)
    {
        printf("0");
        return 0;
    }
    int a[3005] = {0};
    for (int i = 1; i <= n; i++)
    {
        if (scanf("%d", &a[i]) != 1)
            return 1;
    }
    int sum = 0;
    for (int j = 1; j <= m; j++)
    {
        sum += a[j];
    }
    int min_sum = sum;
    for (int i = 1, j = m + 1; j <= n; i++, j++)
    {
        sum = sum - a[i] + a[j];
        if (sum < min_sum)
            min_sum = sum;
    }
    printf("%d", min_sum);
    return 0;
}
