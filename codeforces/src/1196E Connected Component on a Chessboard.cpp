//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
输出一行坐标 (1, i)，i 从 1 到 2b。
一条黑白交替的直线，黑白对数量相等 → 满足 b==w 情形。
保证 b >= w（多的那个放 b）。
s 用来控制输出的列偏移（交换后原棋盘镜像意义，用 s=2 或 s=1 区分）
关键判据：令 b -= w+1，若超过 2w 则无解输出 NO。
先放一条黑白相间的"骨架"列：坐标 (2, s+i)，i 从 0 到 2w，共 2w+1 个格子。
这条列由 w 段白+交错构成，产生 w 个白-白相邻、w+1 个… 具体数量关系对应构造核心
在骨架上"挂"额外的黑格来增加黑色相邻对，挂的位置选择在黑色格子侧边（s+(i<<1|1) 选奇数偏移，对应黑色孔位），实现 +1 个黑色对而不破坏白色对计数
*/
#include <bits/stdc++.h>
using namespace std;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
template<class T>
void write(T x) {
    if (x < 0) { putchar('-'); x = -x; }
    T y = 1;
    int len = 1;
    for (; y <= x/10; y *= 10) ++len;
    for (; len; --len, x %= y, y /= 10) putchar(x/y+48);
}
int q, b, w, s;
int main() {
    q = rd();
    while (q--) {
        b = rd(), w = rd();
        if (b == w) {
            cout << "YES\n";
            for (int i = 1; i <= b<<1; ++i)
                putchar('1'), putchar(' '), write(i), putchar('\n');
        } else {
            b < w ? (swap(b,w), s = 2) : s = 1;
            if ((b-=w+1) > w<<1) { puts("NO"); continue; }
            puts("YES");
            for (int i = 0; i <= w<<1; ++i)
                putchar('2'), putchar(' '), write(s+i), putchar('\n');
            if (b <= w) {
                for (int i = 0; i < b; ++i)
                    putchar('1'), putchar(' '), write(s+(i<<1|1)), putchar('\n');
            } else {
                for (int i = 0; i < w; ++i)
                    putchar('1'), putchar(' '), write(s+(i<<1|1)), putchar('\n');
                b -= w;
                for (int i = 0; i < b; ++i)
                    putchar('3'), putchar(' '), write(s+(i<<1|1)), putchar('\n');
            }
        }
    }
    return 0;
}