/*
 * 4.14_caesar_cipher.c —— 凯撒密码：每个字母往后移 3 位
 * 来源：PTA 实验4 第14题（凯撒密码）
 * 日期：2026-12-18
 * 思路：1) 一行里有空格，scanf("%s") 读不了整行，用 fgets 读整行，再用 strcspn 把行尾的 \r\n 截掉；
 *       2) 用指针遍历，大小写分开处理，各自 (c - 组头 + 3) % 26 + 组头，实现「z 后面回到 a」；
 *       3) 非字母字符原样保留。
 * 要点：字母的环形移位一律用取模，不用 if 特判越界；
 *       小写用 'a' 当基准、大写用 'A' 当基准，两组别混。
 * 坑：暂无记录。
 */
#include <stdio.h>
#include <string.h>
int main()
{
    char str[1005];
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\r\n")] = '\0';
    char *p = str;
    while (*p != '\0')
    {
        if (*p >= 'a' && *p <= 'z')
        {
            *p = (*p - 'a' + 3) % 26 + 'a';
        }
        else if (*p >= 'A' && *p <= 'Z')
        {
            *p = (*p - 'A' + 3) % 26 + 'A';
        }
        p++;
    }
    printf("%s\n", str);
    return 0;
}
