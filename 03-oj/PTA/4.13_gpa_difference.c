/*
 * 4.13_gpa_difference.c —— 两个班级的 GPA 之差
 * 来源：PTA 实验4 第13题（GPA）
 * 日期：2026-12-18
 * 思路：1) A、B 两班的输入格式一样，用外层 for (j = 0; j < 2; j++) 跑两遍，结果存进 GP[j]；
 *       2) 每班先读课数 n，再读 n 行「学分 表现」；表现是 'P' 或 'N' 的直接 continue 跳过（不记入）；
 *       3) 边读边累加 ΣSi 和 Σ(Si×Ci)，读完一除就是该班 GPA；
 *       4) 两班差值的绝对值不超过 0.01 就输出 0.00，否则输出差值。
 * 要点：GPA = Σ(Si×Ci) / ΣSi，分子分母都不是「课程门数」而是「学分」；
 *       表现是数字串（如 "10"），用 atoi 转成整数。
 * 建议：Si[]、Ci[][] 两个数组读了却没用上，存进局部变量就行；
 *       判断写成 fabs(res) > 0.01 比 || 连两个不等式直白。
 */
#include <stdio.h>
#include <stdlib.h>
int main()
{
    double GP[2];
    for (int j = 0; j < 2; j++)
    {
        int n;
        if (scanf("%d", &n) != 1)
            return 1;
        int Si[105] = {0};
        char Ci[105][105] = {0};
        double sum_Si = 0;
        double sum_Si_Ci = 0;
        for (int i = 0; i < n; i++)
        {

            if (scanf("%d %s", &Si[i], Ci[i]) != 2)
                return 1;
            if (Ci[i][0] == 'N' || Ci[i][0] == 'P')
                continue;
            sum_Si += Si[i];
            sum_Si_Ci += Si[i] * atoi(Ci[i]);
        }
        GP[j] = sum_Si_Ci / sum_Si;
    }
    printf("%.2f", GP[0] - GP[1] > 0.01 || GP[0] - GP[1] < -0.01 ? GP[0] - GP[1] : 0.00);
    return 0;
}
