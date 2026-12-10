//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
逐对相邻元素 (a[i-1], a[i]) 分类：

当前 a[i-1]	a[i]	处理
1	2	+3
1	3	+4
2	1	+3
2	其他	Infinite
3	1	+4
3	其他	Infinite
特判修正：当出现连续三元组 3,1,2 时，额外 ans -= 1（这是规则中的一个小陷阱：先按 (1,2) 加了 3，再按前面 (3,1) 的 4 算，实际应该是 3+4-1=6，所以减去多算的 1）。

最终：若中间没有触发 Infinite，输出 Finite 和总得分；否则输出 Infinite
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
using namespace std;

constexpr int N = 101;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
int n, a[N], ans;
int main() {
    fast;
    n = rd();
    rep(i,n) a[i] = rd();
    for (int i = 2; i <= n; ++i) {
        if (a[i-2] == 3 && a[i-1] == 1 && a[i] == 2) ans -= 1;
        if (a[i-1] == 1) { if (a[i] == 2) ans += 3; else ans += 4; }
        if (a[i-1] == 2) {
            if (a[i] == 1) ans += 3;
            else { cout << "Infinite"; return 0; }
        }
        if (a[i-1] == 3) {
            if (a[i] == 1) ans += 4;
            else { cout << "Infinite"; return 0; }
        }
    }
    cout << "Finite\n" << ans;
    return 0;
}