//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
N = 1e4+10：元素值域上限。
M = 55：集合数量上限。
a[i] 是 bitset<N>，第 i 个集合用位向量表示，第 j 位=1 表示集合 i 包含元素 j。
读入 m 为集合数。
第二次 rd() 读入一个被丢弃的数字（可能是元素总数 n，题目读入 m n，但这里 m 后跟着的 n 没用，直接丢弃）
a[i].set(rd())：读入一个元素值元素编号，将第 (元素编号) 位置 1。
对新集合 a[i]，和之前所有集合 a[j] 逐个做按位与。
(a[i]&a[j]).none()：若交集为空（所有位都不是 1），则说明集合 i 与 j 无公共元素 → 输出 "impossible" 并返回。
若所有 i 都与之前所有 j 有交集 → 循环结束，输出 "possible"。
*/
#include <bits/stdc++.h>
using namespace std;

constexpr int N = 1e4+10, M = 55;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int m;
bitset<N> a[M];
void solve() {
    m = rd(); rd();
    for (int i = 1, x; i <= m; i++) {
        x = rd();
        while (x--) a[i].set(rd());
        for (int j = 1; j < i; j++)
            if ((a[i]&a[j]).none())
                return (void)puts("impossible");
    }
    puts("possible");
}

int main() {
    solve();
    return 0;
}