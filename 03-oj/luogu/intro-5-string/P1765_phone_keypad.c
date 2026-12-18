/*
 * P1765_phone_keypad.c —— 手机键盘：算按下某个字母要按几下
 * 来源：自己做做的（洛谷【入门5】字符串 题单）
 * 题目：https://www.luogu.com.cn/problem/P1765
 * 日期：2026-12-18
 * 思路：1) 一行里有空格，scanf("%s") 读不了整行，用 getchar() 一次吃一个字符，直到换行；
 *       2) 字母按键盘分组：abc、def、ghi、jkl、mno、pqrs、tuv、wxyz，组内第几个就按几下；
 *       3) 用「c - 组尾 <= 0」从前往后依次判断落在哪一组，再用 c - 组头 + 1 得到按几下；
 *       4) 空格按 1 下算。
 * 要点：字符就是小整数，减掉组头就得到组内序号；
 *       分组判断靠从前往后排除，不需要查表。
 * 建议：while ((c = getchar()) != '\n') 没判 EOF，输入末尾没有换行会死循环，
 *       写成 c != '\n' && c != EOF 更稳。
 */
#include <stdio.h>
int main()
{

    int c;
    int time = 0;
    while ((c = getchar()) != '\n')
    {
        if (c == ' ')
            time++;
        else if (c - 'c' <= 0)
        {
            time += c - 'a' + 1;
        }
        else if (c - 'f' <= 0)
        {
            time += c - 'd' + 1;
        }
        else if (c - 'i' <= 0)
        {
            time += c - 'g' + 1;
        }
        else if (c - 'l' <= 0)
        {
            time += c - 'j' + 1;
        }
        else if (c - 'o' <= 0)
        {
            time += c - 'm' + 1;
        }
        else if (c - 's' <= 0)
        {
            time += c - 'p' + 1;
        }
        else if (c - 'v' <= 0)
        {
            time += c - 't' + 1;
        }
        else if (c - 'z' <= 0)
        {
            time += c - 'w' + 1;
        }
    }
    printf("%d", time);
    return 0;
}
