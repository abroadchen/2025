//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
初始：左边界 l = -inf，右边界 r = +inf，上边界 up = +inf，下边界 down = -inf。
维护的是可行点集合的包围盒。
每次读入一个条件 (x, y, f[1..4])
左侧没约束时，左边界至少要到 x
上方没约束，上边界最多到 y
右侧没约束，右边界最多到 x
下方没约束，下边界至少到 y
若 l<=r（横向有可行范围）且 down<=up（纵向有可行范围）→ 至少存在一个可行点，输出 1 + 该范围内任一点（取 (l, down)）。
否则输出 0（无解）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

constexpr int N = 1e5;
struct node { int x, y, f[5]; } a[N+5];


void solve() {
    int r = N, up = N, l = -N, down = -N, n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i].x >> a[i].y;
        for (int j = 1; j <= 4; j++) cin >> a[i].f[j];
        if (a[i].f[1] == 0) l = max(l,a[i].x);
        if (a[i].f[2] == 0) up = min(up,a[i].y);
        if (a[i].f[3] == 0) r = min(r,a[i].x);
        if (a[i].f[4] == 0) down = max(down,a[i].y);
    }
    if (l <= r && down <= up) cout << "1 " << l << ' ' << down << '\n';
    else cout << "0\n";
}

signed main() {
    fast;
    int q; cin >> q;
    while (q--) solve();
    return 0;
}