/*
 * 4.09_rotation_center.c —— 判断三个点能不能绕某点旋转后依次落位
 * 来源：PTA 实验4 第9题（一道几何题）
 * 日期：2026-12-16
 * 思路：1) 旋转把 a 送到 b、把 b 送到 c ⇒ P 到三点等距 ⇒ P 是外心（共线则无外心，无解）。
 *       2) 两次用的是同一个转角 ⇒ ∠aPb = ∠bPc ⇒ 等弦 ⇒ |ab| = |bc|，
 *          也就是三角形是以 b 为顶点的等腰。
 *       3) 反过来也成立，所以判据变成：|ab|² == |bc|² 且叉积 ≠ 0。
 * 要点：先把「几何动作」翻译成「长度关系」，再用叉积判共线。
 * 建议：叉积 abx*bcy - aby*bcx 就是向量 ab × bc，0 表示三点共线。
 * 坑：提示里的「绕 (0.5,0.5) 转 90°」是样例 0 1 1 1 1 0 的外心，不是通用解，
 *     照搬成坐标减 0.5 就把坐标算坏了；坐标 ±10⁹，差值到 2×10⁹、平方 4×10¹⁸，
 *     int 必溢出，必须 long long 配 %lld。
 */

#include <stdio.h>
int main(void)
{
    long long ax, ay, bx, by, cx, cy;
    if (scanf("%lld %lld %lld %lld %lld %lld",
              &ax, &ay, &bx, &by, &cx, &cy) != 6)
        return 1;

    long long abx = bx - ax, aby = by - ay;
    long long bcx = cx - bx, bcy = cy - by;

    long long ab2 = abx * abx + aby * aby;
    long long bc2 = bcx * bcx + bcy * bcy;
    long long cross = abx * bcy - aby * bcx;

    if (ab2 == bc2 && cross != 0)
        printf("yes");
    else
        printf("no");
    return 0;
}
