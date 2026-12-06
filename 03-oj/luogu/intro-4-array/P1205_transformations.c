/*
 * P1205_transformations.c —— 方块转换：判断 n×n 图案经过 7 种变换中的哪一种能变成目标图案
 * 来源：自己做做的（洛谷【入门4】数组 题单）
 * 题目：https://www.luogu.com.cn/problem/P1205
 * 日期：2026-12-06
 * 思路：1) 七种变换里 1~3 是旋转、4 是左右镜像、5 是镜像后再转、6 是不变、7 是都不行，
 *          所以挨个试、命中就打印编号并 return，天然满足题目「多种可成立时取序号最小」；
 *       2) 旋转不用背公式，顺时针 90° = 先转置（d[i][j] = s[j][i]）再把每行左右翻转，
 *          两个下标都倒就是 180°，只倒列就是镜像；
 *       3) 每个变换都算到一个临时数组里，源图案 orig 全程不动 —— 一旦原地改，
 *          后面几次比较都建立在脏数据上；
 *       4) 5 是「先镜像再转」，这个顺序不能和「先转再镜像」对调，两者差一次左右翻转。
 * 要点：四种下标写法（d[i][j] = ...）：
 *         顺时针 90°  -> s[n-1-j][i]
 *         顺时针 180° -> s[n-1-i][n-1-j]
 *         顺时针 270° -> s[j][n-1-i]
 *         左右镜像    -> s[i][n-1-j]
 *       判断相等用逐格比较的 same()，比 strcmp 整行更直观，也不依赖每行都带 '\0'。
 * 坑：第一版把三个变换函数都声明成 int 却一个值都不返回，又被当数组传回去，
 *     gcc 报 4 个 "passing argument 1 of 'xxx' makes pointer from integer without a cast"，编译不过；
 *     而且 vetical() 写成了「每行整行交换两次」，换过去又换回来，等于什么都没做；
 *     最迷惑的是编号对不上：转置(镜像(A)) 实际是顺时针 270°，却打印 1。
 *     3480 组对拍里错 2704 组（77.7%），只有「无效转换」那一类碰巧对。
 * 建议：实在记不住公式就当场推 —— 画一个 1 2 3 / 4 5 6 / 7 8 9，转一下，
 *       看 1 和 7 落到哪两个格子，两个点就能定死整个公式。
 */
#include <stdio.h>

char orig[15][15], targ[15][15], tmp[15][15];
int n;

void rot90(char d[15][15], char s[15][15])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            d[i][j] = s[n - 1 - j][i];
}
void rot180(char d[15][15], char s[15][15])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            d[i][j] = s[n - 1 - i][n - 1 - j];
}
void rot270(char d[15][15], char s[15][15])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            d[i][j] = s[j][n - 1 - i];
}
void mirror(char d[15][15], char s[15][15])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            d[i][j] = s[i][n - 1 - j];
}
int same(char a[15][15], char b[15][15])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j] != b[i][j])
                return 0;
    return 1;
}

int main(void)
{
    if (scanf("%d", &n) != 1)
        return 1;
    for (int i = 0; i < n; i++)
        scanf("%14s", orig[i]);
    for (int i = 0; i < n; i++)
        scanf("%14s", targ[i]);

    rot90(tmp, orig);
    if (same(tmp, targ)) { printf("1\n"); return 0; }
    rot180(tmp, orig);
    if (same(tmp, targ)) { printf("2\n"); return 0; }
    rot270(tmp, orig);
    if (same(tmp, targ)) { printf("3\n"); return 0; }
    mirror(tmp, orig);
    if (same(tmp, targ)) { printf("4\n"); return 0; }

    char refl[15][15];
    mirror(refl, orig);
    rot90(tmp, refl);
    if (same(tmp, targ)) { printf("5\n"); return 0; }
    rot180(tmp, refl);
    if (same(tmp, targ)) { printf("5\n"); return 0; }
    rot270(tmp, refl);
    if (same(tmp, targ)) { printf("5\n"); return 0; }

    if (same(orig, targ)) { printf("6\n"); return 0; }
    printf("7\n");
    return 0;
}
