/*
 * P5015_title_count.c —— 标题统计：数一行里除空格和换行以外的字符个数
 * 来源：自己做做的（洛谷【入门5】字符串 题单，原题 NOIP 2018 普及组 T1）
 * 题目：https://www.luogu.com.cn/problem/P5015
 * 日期：2026-12-08
 * 思路：1) 这一行含空格，而 scanf("%s") 遇到空格就停，所以必须用 fgets 整行读进来；
 *       2) 挨个字符走，既不是空格也不是换行就 cha++；
 *       3) 打印 cha。
 * 要点：fgets 会把行末的换行符也一起吃进来，必须显式排除 '\n'，否则每行都会多算一个；
 *       题目长度上限 |s| <= 5，所以 char tit[6] 刚好装得下 5 个字符 + '\0'。
 * 坑：没有，一次就过。
 * 建议：1) fgets 的返回值没检查，EOF 时会拿着没改动的内容继续往下跑；
 *       2) 第 9 行 ' '&& 与 !='\n' 的空格排版松紧不一致，Shift+Alt+F 格式化一下会整齐；
 *       3) char tit[6] = {0}; 里的 {0} 其实用不上 —— fgets 保证写进来的内容一定以 '\0' 结尾。
 */
#include <stdio.h>
int main()
{
    char tit[6] = {0};
    fgets(tit, sizeof(tit), stdin);
    int cha = 0;
    for (int i = 0; tit[i] != '\0'; i++)
    {
        if (tit[i] != ' '&&tit[i] !='\n')
            cha++;
    }
    printf("%d", cha);
    return 0;
}
