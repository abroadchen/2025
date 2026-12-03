//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
按二进制第 i 位（i=0..7）‍把 1..n 分成两组：

a：第 i 位为 1 的数；
b：第 i 位为 0 的数。
若其中一组为空则停。
询问裁判返回 c，用 ans = max(ans, c) 取累计最大值。
最后输出 "-1 ans" 作为答案行（-1 常表示"提问结束，给出最终答案"）

判断 j 的第 i 个二进制位（从右往左数，最低位是第 0 位）是否为 1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<n; i++)
using namespace std;

constexpr int N = 105;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int n;
void solve() {
    n = rd();
    int ans = 0;
    rep(i,8) {
        vector<int> a, b;
        for (int j = 1; j <= n; j++) { if (j>>i&1) a.push_back(j); else b.push_back(j); }
        if (a.empty() || b.empty()) break;
        cout << a.size() << ' ' << b.size() << ' ';
        for (int j : a) cout << j << ' ';
        for (int j : b) cout << j << ' ';
        cout << endl;
        int c = rd();
        ans = max(ans, c);
    }
    cout << "-1 " << ans << endl;
}

int main() {
    fast;
    int T; cin >> T;
    while (T--) solve();
    return 0;
}