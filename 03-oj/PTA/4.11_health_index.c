/*
 * 4.11_health_index.c —— 按男女标准判断一组健康指数超没超范围
 * 来源：PTA 实验4 第11题
 * 日期：2026-12-16
 * 思路：1) 5 项指标各自的上下限是固定的，先按性别各存一份上下限数组。
 *       2) 每条记录读进 sex + 5 个 %lf，落在 [min, max] 外就 sum++。
 *       3) 全在范围内打 normal，否则打超标的项数。
 * 要点：上下限用数组装，判断就是一条 for 循环，不用写 5 段 if。
 *       男女分支只在选哪套上下限，其余逻辑完全共享。
 * 建议：`sum` 改成 `bad` 之类更贴近语义的名字；m/f 只比 sex[0] 够了，但要知道只认首字母。
 * 坑：没有坑。实测 m 1.0 1.5 130 35 200 → 3，m 标准范围内 → normal。
 */

#include <stdio.h>
int main()
{
    double M_min[5] = {4.0, 3.5, 120, 42, 100};
    double W_min[5] = {4.0, 3.5, 110, 36, 100};
    double M_max[5] = {10.0, 5.5, 160, 48, 300};
    double W_max[5] = {10.0, 5.5, 150, 40, 300};
    char sex[10];
    double index[5];
    int n;
    if (scanf("%d", &n) != 1)
        return 1;
    for (int j = 0; j < n; j++)
    {
        if (scanf("%s %lf %lf %lf %lf %lf", sex, &index[0], &index[1], &index[2], &index[3], &index[4]) != 6)
            return 1;
        int sum = 0;
        if (sex[0] == 'm')
        {
            for (int i = 0; i < 5; i++)
            {
                if (index[i] < M_min[i] || index[i] > M_max[i])
                    sum++;
            }
        }
        else
        {
            for (int i = 0; i < 5; i++)
            {
                if (index[i] < W_min[i] || index[i] > W_max[i])
                    sum++;
            }
        }
        if (sum==0)
            printf("normal\n");
        else
            printf("%d\n", sum);
    }
    return 0;
}
