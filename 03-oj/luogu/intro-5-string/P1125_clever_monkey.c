/*
 * P1125_clever_monkey.c —— 笨小猴：数出出现次数最多和最少的字母，差是质数就 Lucky Word
 * 来源：自己做做的（洛谷【入门5】字符串 题单，原题 NOIP 2008 提高组）
 * 题目：https://www.luogu.com.cn/problem/P1125
 * 日期：2026-12-07
 * 思路：1) 开 26 个计数格，扫一遍单词，num[ch - 'a']++ 直接完成统计；
 *       2) 再扫一遍 26 个格子：最大的照常更新；最小的要跳过 0（没出现过的字母不算），
 *          这样「全词只有一种字母」时最大值和最小值相等，差为 0，自然判成 No Answer；
 *       3) 差是不是质数交给 prime()：n <= 1 不是质数、2 是质数、偶数直接否、再试奇数因子；
 *       4) 是质数就打 "Lucky Word" + 差值，否则打 "No Answer" + 0。
 * 要点：这题是「计数数组 + 判定」的标准组合；
 *       最小值只能在「出现过」的字母里找，漏掉 != 0 这个条件就会永远得到 0。
 * 建议：1) minn 的初值 100 正好等于题目长度上限，是全词同一个字母时「刚好够」——
 *          把上限改成 200 就会错，建议初值给 1000 或改成「第一次遇到非零就赋值」；
 *       2) int d = maxn - minn; 算出来了，下面 printf 却又重算一遍 maxn - minn，直接用 d；
 *       3) prime() 里的 i * i <= n 在 n 很大时会溢出，通用写法是 i <= n / i
 *          （这题差值最大 100，没有实际风险，但习惯要立住）；
 *       4) num[str[i] - 'a'] 隐含「输入只有小写字母」这个前提，
 *          题目保证了，但要知道换一道题就可能越界。
 */
#include <stdio.h>
int prime(int n)
{
    if (n <= 1)
        return 0;
    if (n == 2)
        return 1;
    if (n % 2 == 0)
        return 0;
    for (int i = 3; i * i <= n; i += 2)
    {
        if (n % i == 0)
            return 0;
    }
    return 1;
}
int main()
{
    char str[105];
    scanf("%s", str);
    int num[26] = {0};
    for (int i = 0; str[i] != '\0'; i++)
    {
        num[str[i] - 'a']++;
    }
    int maxn = 0, minn = 100;
    for (int i = 0; i < 26; i++)
    {
        if (num[i] > maxn)
            maxn = num[i];
        if (num[i] != 0 && num[i] < minn)
            minn = num[i];
    }
    int d = maxn - minn;
    if (prime(d))
    {
        printf("Lucky Word\n%d", maxn - minn);
    }
    else
    {
        printf("No Answer\n0");
    }
    return 0;
}
