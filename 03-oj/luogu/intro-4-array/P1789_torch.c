/*
 * P1789_torch.c —— 插火把：n x n 方阵里放 m 个火把、k 个萤石，数有几格没被照亮
 * 来源：洛谷 P1789 【Mc生存】插火把（题单【入门4】数组）
 * 题目：https://www.luogu.com.cn/problem/P1789
 * 日期：2026-12-05
 * 思路：1) 问的是「有几格是黑的」，而每个光源做的事都是把一片格子标成「亮」——
 *          典型的二维标记数组，标记完扫一遍数 0 就行
 *       2) 关键是搞清楚每种光源照亮的形状。萤石是 5x5 的正方形；火把不是方形，是菱形：
 *              . . * . .
 *              . * * * .
 *              * * 火 * *
 *              . * * * .
 *              . . * . .
 *          仔细看每一格都满足 |dx| + |dy| <= 2（曼哈顿距离），一共 13 格
 *       3) 于是两个光源可以共用同一套 -2..2 的双重循环，
 *          火把只多一句 if (abs(dx) + abs(dy) > 2) continue;
 *       4) 坐标从 1 开始，数组开 105x105（n <= 100），越界的位置直接跳过不标
 * 要点：火把是菱形、萤石是方形，这是本题唯一的坎
 *       同一格被照亮多次也只标一次，所以多个光源重叠时不用专门去重
 * 坑： 1) 火把若按 5x5 方块写，四个角 (±2, ±2) 会多照亮
 *       2) 火把若按十字写，又会少照亮四个斜角 —— 两种错法都让答案偏
 *       3) 边界判断不能省：x + dx 可能小于 1，负下标会直接崩
 * 建议：如果 m 到 10^5 级别，逐格标记会超时，那时要换成二维差分数组；
 *       本题 m <= 25、n <= 100，暴力标记完全够用
 */
#include <stdio.h>
#include <stdlib.h>
int main()
{
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3)
        return 1;
    int light[105][105] = {0};
    for (int i = 0; i < m; i++)
    {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2)
            return 1;
        for (int dx = -2; dx <= 2; dx++)
        {
            for (int dy = -2; dy <= 2; dy++)
            {
                if (abs(dx) + abs(dy) > 2)
                    continue;
                int nx = x + dx, ny = y + dy;
                if (nx > 0 && nx <= n && ny > 0 && ny <= n)
                {
                    light[nx][ny] = 1;
                }
            }
        }
    }
    for (int i = 0; i < k; i++)
    {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2)
            return 1;
        for (int dx = -2; dx <= 2; dx++)
        {
            for (int dy = -2; dy <= 2; dy++)
            {
                int nx = x + dx, ny = y + dy;
                if (nx > 0 && nx <= n && ny > 0 && ny <= n)
                {
                    light[nx][ny] = 1;
                }
            }
        }
    }
    int dark = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (light[i][j] == 0)
                dark++;
        }
    }
    printf("%d", dark);
    return 0;
}
