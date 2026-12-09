//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
n：总天数。
a：初始某资源（如"充电宝次数"/"备用干"），每次消耗。
b：c 的初始值（把 c 初始化成 b）。
c：当前"续航值"（如当前日期连续天数、当前能量）
每天读入 x（通常表示"今天是否可以充电/是晴天"等）。
若当前续航 c=0（已耗尽）：只能用备用 a 来"续命"——如果 x 非 0 就 c++ 恢复一次，同时 a--（消耗掉一次备用机会）。
若 c>0：分两种处理：
若 c==b（已满）或 x==0（今天不能充电）或 a==0（备用耗尽）：仅 c--（正常消耗一天续航，不充电）。
否则：a--（用备用）且若 x 非 0 则 c++（充电 / 消耗备用换停电）。
终止条件：a 和 c 都为 0（资源全耗尽）或到第 n 天
输出最终天数 ans
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int main() {
    fast;
    int n = rd(), a = rd(), b = rd(), c = b, ans = 1;
    for (; ans <= n; ++ans) {
        int x = rd();
        if (!c) { if (x) ++c; --a; }
        else {
            if (c == b || !x || !a) --c;
            else { --a; if (x) ++c; }
        }
        if (!a && !c || ans == n) break;
    }
    cout << ans << '\n';
    return 0;
}