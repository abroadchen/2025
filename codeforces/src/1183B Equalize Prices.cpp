//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
要存在一个x ，使所有数都在 [x-k, x+k] 中，等价于最大数和最小数之差不能太大，即 mx - mn ≤ 2k。
k<<1 就是 2*k（位运算左移一位等于乘 2）。
若满足条件，取 x = mn + k 即可——此时最小值 mn 变成 mn + k（加 k得到 x），最大值 mx ≤ mn + 2k 则减 k 得到 mn + k = x，所以 mn+k 是可行的 x。
否则输出 -1 表示不存在
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 110, inf = 1e9;
int q, mn, mx, n, k, a[N];
int main() {
    fast;
    cin >> q;
    while (q--) {
        mx = -1, mn = inf; cin >> n >> k;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            mx = max(mx,a[i]); mn = min(mn,a[i]);
        }
        if (mx - mn <= k<<1) cout << mn+k << '\n';
        else cout << "-1\n";
    }
    return 0;
}