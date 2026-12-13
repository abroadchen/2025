//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
vis[v] = 0 表示未访问；
访问到未涂色的邻居就给其涂当前颜色 f，然后令下一层换色 x（1↔2 交替）。这是标准二分图染色。
清空邻接表，读入 m 条边建无向图，从点 1 以颜色 1 开始 DFS。
统计颜色 1 与颜色 2 的顶点数，选择数量较少的那一侧，输出其个数和点编号
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define int long long
using namespace std;

constexpr int N = 2e5+5;

vector<int> g[N];
int vis[N];
void dfs(int u, int f) {
    for (auto v : g[u]) if (vis[v] == 0) {
        vis[v] = f;
        int x = 0;
        if (f == 1) x = 2; else x = 1;
        dfs(v,x);
    }
}

int n, m;
void solve() {
    cin >> n >> m;
    rep(i,n) { g[i].clear(); vis[i] = 0; }
    rep(i,m) { int x, y; cin >> x >> y; g[x].push_back(y), g[y].push_back(x); }
    dfs(1,1);
    int c1 = 0, c2 = 0;
    rep(i,n) { c1 += vis[i] == 1; c2 += vis[i] == 2; }
    int ans = 0;
    if (c1 < c2) ans = 1; else ans = 2;
    int cnt = 0;
    rep(i,n) if (vis[i] == ans) cnt++;
    cout << cnt << '\n';
    rep(i,n) if (vis[i] == ans) cout << i << ' ';
    cout << '\n';
}

signed main() {
    fast;
    int T; cin >> T;
    while (T--) solve();
    return 0;
}