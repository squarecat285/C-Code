/*
 * P1320_compress_decode.c —— 压缩技术（续集版）：把 01 点阵压缩成「N + 交替的连续个数」
 * 来源：自己做做的（洛谷【入门4】数组 题单）
 * 题目：https://www.luogu.com.cn/problem/P1320
 * 日期：2026-12-06
 * 思路：1) 输入是一整块点阵、没给行数，但每行长度就是边长 n，所以读第一行用 strlen 就拿到 n；
 *       2) 知道 n 之后只剩 n-1 行可读，用 for 数着读，读完就停，不必等 EOF；
 *       3) 把矩阵拉平成一串 0/1 依次走，当前值和 target 相同就 count++，
 *          不同就输出 count 再换边（target = 1 - target、count = 1）；
 *       4) 开头若是 1，第一个数应该是 0 —— 靠 count 初值 0 自然得到，不用特判。
 * 要点：交替压缩的本质就是「数每一段连续的长度」，边读边比，不用先把整串存下来。
 * 坑：第一版写成 while (scanf("%s", grid[N]) != EOF) 靠 EOF 结束循环。
 *     洛谷上没问题（数据是文件，喂完就是 EOF），但本地终端手打永远不给 EOF，
 *     程序一直等下一行，看着像「卡住 / 出不来数」：我实测只喂 4 行再 timeout，
 *     退出码 137、零输出。改成「先读第一行得 n，再数着读 n-1 行」就彻底不依赖 EOF。
 * 建议：题目给了个数（这里是第一行的长度）就用它当循环次数，
 *       只有题目明说「读到文件结束」时才用 EOF。
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char grid[205][205];

    /* 先读第一行，它的长度就是边长 n */
    if (scanf("%204s", grid[0]) != 1)
        return 1;
    int n = (int)strlen(grid[0]);

    /* 再读剩下的 n-1 行，读完就停，不用等 EOF */
    for (int i = 1; i < n; i++)
        if (scanf("%204s", grid[i]) != 1)
            return 1;

    printf("%d", n);

    int target = 0;
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int bit = grid[i][j] - '0';
            if (bit == target)
                count++;
            else
            {
                printf(" %d", count);
                target = 1 - target;
                count = 1;
            }
        }
    }
    printf(" %d\n", count);
    return 0;
}
