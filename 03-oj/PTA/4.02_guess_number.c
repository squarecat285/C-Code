/*
 * 4.02_guess_number.c —— 猜数字游戏：按猜中时用了几次给不同评语
 * 来源：PTA 实验4 第2题
 * 日期：2026-12-14
 * 思路：1) 先读答案 answer 和允许次数 limit。
 *       2) 然后一轮一轮地读猜测，每读到一次就 n++，记下「这是第几次」。
 *       3) 循环有三种收场：猜对、输入负数、次数用完。用一个 first 标记
 *          「是不是以失败收场」，收场之后再统一给输出。
 *       4) 结束时按 n 落在哪一档给评语：1 次 Bingo、2~3 次 Lucky You、其余 Good Guess。
 * 要点：判断的先后顺序决定结果。先比大于、再比小于、最后才用 else 兜住相等，
 *       这样猜对时不会先打一句 Too big。
 * 建议：`for (;;)` 加三个 break 能写对，但也可以让循环条件自己表达「还没结束」，
 *       把 n 和 first 的维护收进一处，出错的地方会少一些。
 */

#include <stdio.h>
int main()
{
    int answer, limit;
    if (scanf("%d %d", &answer, &limit) != 2)
        return 1;
    int n = 0, guess, first = 0;
    for (;;)
    {
        if (scanf("%d", &guess) != 1)
            return 1;
        n++;
        if (guess < 0)
        {
            first = 1;
            break;
        }
        if (guess > answer)
            printf("Too big\n");
        else if (guess < answer)
            printf("Too small\n");
        else if (guess == answer)
            break;
        if (n == limit)
        {
            first = 1;
            break;
        }
    }
    if (first == 1)
    {
        printf("Game Over");
        return 0;
    }
    if (n == 1)
        printf("Bingo!");
    else if (n <= 3)
        printf("Lucky You!");
    else
        printf("Good Guess!");
    return 0;
}

