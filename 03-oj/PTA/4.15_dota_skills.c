/*
 * 4.15_dota_skills.c —— 打 dotaⅡ：按 Q/W/E 攒元素，按 R 按当前三元素放出技能
 * 来源：PTA 实验4 第15题（打dotaⅡ）
 * 日期：2026-12-17
 * 思路：1) 元素最多留 3 个，满了再按就顶掉最老的那个 → 环形缓冲，指针写满 3 格就绕回开头。
 *       2) 题目说元素顺序无关（wee 和 ewe 都算 EEW）→ 把 3 个元素排序后查表。
 *       3) 排序在副本 t 上做，st 不动 —— st 的格子先后是「谁最老」的信息，不能排乱。
 *       4) 按 R 时元素不消失，所以只查表、不改 st；不足 3 个就打 FFFFFFFK。
 * 要点：环形缓冲靠 `if (w == st + 3) w = st;` 绕回；`*w = c` 写满后自动覆盖最老的。
 *       表要跟排序后的顺序一一对应：EEE EEQ EEW EQQ EQW EWW QQQ QQW QWW WWW。
 *       输入是长度 10^6 的串，用 getchar 边读边处理，不用存整个串。
 * 建议：排序那段用指针只是为了练指针，写下标 `for (int i=0;i<2;i++)` 完全等价，
 *       指针不算加分项，写对才是。
 * 坑：getchar 要用 int 接、跟 EOF 比（不是 char + '\0'）；
 *     技能名 Alacrity 别写成 Alarity；表若不按 E<Q<W 排好，只排一半就会查错。
 */

#include <stdio.h>

static const char combo[10][4] = {
    "EEE", "EEQ", "EEW", "EQQ", "EQW", "EWW", "QQQ", "QQW", "QWW", "WWW"
};
static const char *skill[10] = {
    "Sun Strike", "Forge Spirit", "Chaos Meteor", "Ice Wall", "Deafening Blast",
    "Alacrity", "Cold Snap", "Ghost Walk", "Tornado", "EMP"
};

int main(void)
{
    char st[3] = {0};
    char *w = st;
    int n = 0;
    int c;

    while ((c = getchar()) != EOF)
    {
        if (c == 'Q' || c == 'W' || c == 'E')
        {
            *w = (char)c;
            w++;
            if (w == st + 3)
                w = st;
            if (n < 3)
                n++;
        }
        else if (c == 'R')
        {
            if (n < 3)
            {
                printf("FFFFFFFK\n");
                continue;
            }

            char t[3];
            for (int i = 0; i < 3; i++)
                t[i] = st[i];

            for (char *a = t; a < t + 2; a++)
                for (char *b = t; b < t + 2; b++)
                    if (*b > *(b + 1))
                    {
                        char x = *b;
                        *b = *(b + 1);
                        *(b + 1) = x;
                    }

            int i;
            for (i = 0; i < 10; i++)
                if (combo[i][0] == t[0] && combo[i][1] == t[1] && combo[i][2] == t[2])
                    break;
            printf("%s\n", skill[i]);
        }
    }
    return 0;
}
