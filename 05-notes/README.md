# 学习笔记

## 只记三样东西，不要抄书

1. **踩过的坑** —— 比如「`scanf` 读 double 要用 `%lf`，读 float 才用 `%f`」
2. **自己搞懂了的原理** —— 比如「整数除法 `5/2` 得 2；想得小数，至少要有一个操作数是浮点」
3. **还没搞懂的问题** —— 先写下来，学到后面再回来回答

抄书没有用，笔记的价值在于**那是你自己的话**。

## 格式

一个主题一个文件，照 [`_template.md`](_template.md) 抄：

```text
# 标题：一句话说清这是什么坑
- 日期 / 出处 / 关键词
## 现象      ← 我看到了什么。贴真实输出，不要转述
## 原因      ← 为什么会这样，讲到机制
## 教训      ← 以后怎么写，给一句能背下来的话
## 还没搞懂   ← 没有就删掉这节
```

**「现象」这一节最关键。** 一定要贴终端里的**原样输出**（含退出码），不要写「它报错了」这种转述。转述会丢掉关键细节，过半年你自己都看不懂当时发生了什么。

**「教训」里要给一句能背下来的话。** 笔记是给未来的你查的，不是给现在炫耀的。

## 索引

| 文件 | 记的是什么 |
|---|---|
| [`scanf-traps.md`](scanf-traps.md) | scanf 不检查返回值 → 死循环 / 打印垃圾数字 |
| [`uninitialized-variables.md`](uninitialized-variables.md) | 未赋值的局部变量是别人留下的内存垃圾（32758） |
| [`escape-sequences.md`](escape-sequences.md) | `\ ` 不是合法转义；GCC 的「宽容」是巧合不是正确 |
| [`braces-and-if.md`](braces-and-if.md) | `if` 只管紧跟的一句，大括号不能省 |
| [`duplicate-statements.md`](duplicate-statements.md) | 改代码时只加不删，输入被读两次 |
| [`switch-case-scope.md`](switch-case-scope.md) | `case` 是标签不是块，不同分支的同名变量会重定义 |
| [`exam-cheatsheet.md`](exam-cheatsheet.md) | **考前速查**：三大结构 + 数组的模板与全部踩过的坑（不是错题，是汇总） |

## 文件命名

全部小写，用连字符分隔，一个主题一个文件：

```text
05-notes/
├── _template.md            写新笔记时复制这个
├── scanf-traps.md          scanf 的那些坑
├── compile-stages.md       编译的四个阶段
└── data-types.md           数据类型与取值范围
```

## 还没写的

你手上已经有材料了：

**`compile-stages.md`** —— 你跑过 `gcc -E / -S / -c` 并把 `.i` `.s` `.o` 都看过了。把看到的东西记下来：

- 为什么 `.i` 文件有几百行？（`#include<stdio.h>` 被原样塞进来了）
- `.s` 里的汇编你认识几个？
- 四步各自做了什么？

**`data-types.md`** —— 你跑过 `sizeof`。把结果整理成表：

| 类型 | 字节数 | 能表示的范围 |
|---|---|---|
| `char` | | |
| `short` | | |
| `int` | | |
| `long` | | |
| `long long` | | |
| `float` | | |
| `double` | | |

然后回答一个问题：**为什么 `int` 是 4 个字节？** 这背后是机器字长的事，想不通就先记下这个问题。
