/*
 * P1308_word_count.c —— 统计单词数：数一个单词在一篇文章里出现几次、第一次在哪
 * 来源：自己做做的（洛谷【入门5】字符串 题单，原题 NOIP 2011 普及组）
 * 题目：https://www.luogu.com.cn/problem/P1308
 * 日期：2026-12-10
 * 思路：1) 两行都用 fgets 整行读进来，再用 strcspn(s, "\r\n") 去掉行末换行
 *          （文章里有空格，scanf("%s") 会在第一个空格就停下，不能用）；
 *       2) 单词和文章都整体 tolower —— 大小写不改变字符位置，所以第一次出现的位置不受影响，
 *          这样就不用去枚举 2^10 种大小写组合；
 *       3) 不用 strtok 切词（它会把空格改写成 '\0'，原文从此不算数，位置也就没了），
 *          直接按下标扫：对每个 i 判三个条件 ——
 *          左边是行首或空格、右边是行尾或空格、这 wlen 个字符和单词相同；
 *       4) 从左往右扫，第一个命中的 i 就是首次出现的位置。
 * 要点：凡是要求「位置」的题，就不要改原文 —— 只读下标，别切片、别切词；
 *       统一大小写用「整体转小写」，因为它不改变长度和位置，是零代价的。
 * 坑：这题错了两次。第一版四个错：用 word == need[0] 比指针（永远不等，所以恒输出 -1）、
 *     strstr(p, "need[0]||need[1]") 把变量名写进了字符串字面量、
 *     用 strtok 切完再去原文里找位置（空格已被改成 0）、
 *     大小写只翻转了第一个字母。第二版改对思路后，右边界条件又把 == 写成了 !=：
 *     意思是「右边是空格就跳过」，于是独立词全被跳过、长词的前缀反而被算上，
 *     只有「词正好顶到行尾」时因为 i + wlen < n 为假、&& 短路才碰巧对 —— 这种碰巧对最坑。
 * 建议：1) int main() 写成 int main(void)；
 *       2) 用 continue 写「不满足就跳过」时条件要取反，特别容易写反，
 *          改成正向布尔 int left_ok = ..., right_ok = ... 再 if (left_ok && right_ok && ...) 更稳；
 *       3) 命中之后可以让 i += wlen 跳过整个词，少一些无用比较（这题 10^6 也不慢，可改可不改）。
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
int main()
{
    static char word[16];
    static char line[1000005];
    if (fgets(word, sizeof(word), stdin) == NULL)
        return 1;
    word[strcspn(word, "\r\n")] = '\0';
    if (fgets(line, sizeof(line), stdin) == NULL)
        return 1;
    line[strcspn(line, "\r\n")] = '\0';
    int wlen = (int)strlen(word);
    int n = (int)strlen(line);
    if (wlen == 0)
    {
        printf("-1");
        return 0;
    }
    for (int i = 0; i < wlen; i++)
    {
        word[i] = (char)tolower((unsigned char)word[i]);
    }
    for (int i = 0; i < n; i++)
    {
        line[i] = (char)tolower((unsigned char)line[i]);
    }
    int count = 0, first = -1;
    for (int i = 0; i + wlen <= n; i++)
    {
        if (i > 0 && line[i - 1] != ' ')
            continue;
        if (i + wlen < n && line[i + wlen] != ' ')
            continue;
        if (strncmp(line + i, word, (size_t)wlen) == 0)
        {
            count++;
            if (first < 0)
                first = i;
        }
    }
    if (count == 0)
        printf("-1");
    else
    {
        printf("%d %d", count, first);
    }
    return 0;
}
