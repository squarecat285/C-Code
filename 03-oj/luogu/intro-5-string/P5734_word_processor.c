/*
 * P5734_word_processor.c —— 文字处理软件：在一个文档串上做追加、截取、插入、查找四种操作
 * 来源：自己做做的（洛谷【入门5】字符串 题单）
 * 题目：https://www.luogu.com.cn/problem/P5734
 * 日期：2026-12-10
 * 思路：1) 整个文档就是一个 char 数组，四种操作全在原地改它；
 *       2) 追加 → strcat；截取 → 把 [a, a+b-1] 往左搬到 [0, b-1]，再补 '\0'；
 *          插入 → 先把 [a, 末尾] 整体右移 c 格腾出空位，再把新串填进 [a, a+c-1]；
 *       3) 查找 → strstr 返回指针，减去首地址就是下标，返回 NULL 说明没有，输出 -1；
 *       4) main 里用 switch 分派四种操作，每个 case 加大括号，各自声明局部变量。
 * 要点：搬数据先问「谁是源、谁是目标、会不会重叠」——
 *       右移（目标在后）要从后往前搬，左移（目标在前）要从前往后搬，永远先处理会被覆盖的那一端。
 * 坑：func3 的右移写成了 for (i = a; i <= b; i++)，从前往后搬，
 *       结果下标 a 之后的字符还没搬走就被自己刚写下的值覆盖，连末尾的 '\0' 也一起丢了；
 *       '\0' 一丢 printf("%s") 就沿着栈一直往后打，输出变成 "abXYcdcdc" 加一串乱码 ——
 *       既不崩溃也不报警，只是答案错。改成 for (i = b; i >= a; i--) 后，400 组随机对拍全对。
 * 建议：1) char str1[10005] 在最坏情况下不够：初始 100 字 + 100 次 × 100 字 = 10100，
 *          实测会以 0xC0000005（访问冲突）崩掉。题面没限每次插入的 str 多长，改 20005 更稳；
 *       2) func3 手写的那两个循环就是 memmove 的活，
 *          直接 memmove(str1 + a + c, str1 + a, strlen(str1) - a + 1) 就不用操心方向（+1 是带上 '\0'）；
 *       3) 循环里 scanf("%d", &x) 没检查返回值，读失败时 x 还是上一轮的值，switch 会多走一遍；
 *       4) func1 ~ func4 这种名字三个月后回来看不懂，append / cut / insert_at / find 会好读得多。
 */
#include <stdio.h>
#include <string.h>
void func1(char str1[], char str2[])
{
    strcat(str1, str2);
    printf("%s\n", str1);
}
void func2(char str1[], int a, int b)
{

    for (int i = a; i <= a + b - 1; i++)
    {
        str1[i - a] = str1[i];
    }
    str1[b] = '\0';
    printf("%s\n", str1);
}
void func3(char str1[], int a, char str2[])
{
    int b = strlen(str1);
    int c = strlen(str2);
    for (int i = b; i >= a; i--)
    {
        str1[i + c] = str1[i];
    }
    for (int i = a; i <= a + c - 1; i++)
    {
        str1[i] = str2[i - a];
    }
    printf("%s\n", str1);
}
void func4(char str1[], char str2[])
{
    char *pos = strstr(str1, str2);
    if (pos != NULL)
    {
        printf("%d\n", (int)(pos - str1));
    }
    else
    {
        printf("-1\n");
    }
}

int main()
{
    int n;
    if (scanf("%d", &n) != 1)
        return 1;
    char str1[20005];
    if (scanf("%s", str1) != 1)
        return 1;
    for (int i = 0; i < n; i++)
    {
        int x;
        scanf("%d", &x);
        switch (x)
        {
        case 1:
        {
            char str2[105];
            scanf("%s", str2);
            func1(str1, str2);
            break;
        }

        case 2:
        {
            int a, b;
            scanf("%d %d", &a, &b);
            func2(str1, a, b);
            break;
        }
        case 3:
        {
            int a;
            char str3[105];
            scanf("%d %s", &a, str3);
            func3(str1, a, str3);
            break;
        }
        case 4:
        {
            char str4[105];
            scanf("%s", str4);
            func4(str1, str4);
            break;
        }
        }
    }
    return 0;
}
