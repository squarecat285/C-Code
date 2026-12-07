/*
 * P1914_caesar_cipher.c —— 凯撒密码：每个字母向后移动 n 位，z 的下一个是 a
 * 来源：自己做做的（洛谷【入门5】字符串 题单）
 * 题目：https://www.luogu.com.cn/problem/P1914
 * 日期：2026-12-07
 * 思路：1) 先读 n 和原文字符串；n 先在前面取一次模（n %= 26），后面就只需要考虑 0~25；
 *       2) 对每个字母：减 'a' 压到 0~25，加 n 后对 26 取模，自然绕回，最后加回 'a'；
 *       3) 结果写回数组，最后整体输出。
 * 要点：「z 的下一个是 a」这种循环，写取模就自动成立，
 *       不需要 if (c > 'z') c -= 26; 那种特判。
 * 建议：不一定要把结果存回数组 —— 读一个字符、算完直接 putchar，
 *       既省掉 str 这个数组，也少一遍遍历；
 *       另外 scanf 的返回值可以顺手检查一下（!=-1 / !=2 时直接返回）。
 */
#include <stdio.h>
#include <string.h>

int main()
{
    int n;
    char str[55];
    scanf("%d %s", &n, str);
    n = n % 26;
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = (str[i] - 'a' + n) % 26 + 'a';
    }

    printf("%s", str);
    return 0;
}
