/*
 * P1957_mental_arithmetic.c —— 口算练习题：按行解析 2 个或 3 个数据的算式，输出算式和它的长度
 * 来源：自己做做的（洛谷【入门5】字符串 题单）
 * 题目：https://www.luogu.com.cn/problem/P1957
 * 日期：2026-12-08
 * 思路：1) 每行第一个词可能是运算符（a/b/c）也可能是操作数，干脆统一用 %s 读进 char tok[]，
 *          读进来再判断，就不用事先知道这行有几个数据；
 *       2) 首字符是字母 → 记住 op，再读两个整数；否则 atoi(tok) 当第一个操作数，只再读一个；
 *       3) op 定义在循环外面，因为「两个数据」的行要沿用上一行的运算符
 *          （题目保证第一个算式一定有运算符，所以 op 不会用到未初始化值）；
 *       4) 结果和符号用 if / else 求出来，把整条算式 sprintf 进 buf，
 *          先 printf 再 strlen(buf) 得长度 —— 负号和位数变化都不用自己数。
 * 要点：读入格式不固定时，先想办法「统一成一个形状」再处理，%s 读第一个词就是这里的关键；
 *       长度别自己数位数（还要单独处理负号），printf 能格式化出来的东西，sprintf 就能帮你算长度。
 * 坑：else 后面多写了一个 (op == 'c')，编译器把它当成 else 的语句，于是
 *       error: expected ';' before '{' token，后面的 buf 又跟着报 undeclared ——
 *       一个语法错连出三条消息。else 是无条件的，想再判一次必须写 else if。
 * 建议：1) int main() 写成 int main(void)（C 里空括号表示「参数表未指定」，void 才是明确没有）；
 *       2) atoi 遇到非数字返回 0，和真的输入 0 分不清，更稳的是 sscanf(tok, "%d", &a) 看返回值；
 *       3) 这题 a b 只可能是 a/b/c，所以最后那个分支用 else 就够，不必再判。
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main()
{
    int i;
    scanf("%d", &i);
    char op = 0;
    for (int k = 0; k < i; k++)
    {
        char tok[20];
        int a, b;
        scanf("%s", tok);
        if (tok[0] == 'a' || tok[0] == 'b' || tok[0] == 'c')
        {
            op = tok[0];
            scanf("%d %d", &a, &b);
        }
        else
        {
            a = atoi(tok);
            scanf("%d", &b);
        }

        int result;
        char sign;
        if (op == 'a')
        {
            result = a + b;
            sign = '+';
        }
        else if (op == 'b')
        {
            result = a - b;
            sign = '-';
        }
        else
        {
            result = a * b;
            sign = '*';
        }
        char buf[64];
        sprintf(buf, "%d%c%d=%d", a, sign, b, result);
        printf("%s\n%d\n", buf, (int)strlen(buf));
    }
    return 0;
}
