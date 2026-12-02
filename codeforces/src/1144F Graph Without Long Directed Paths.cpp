//
// Created by Psy.C on 2026/12/2.
//

/**
真正学会的起点..
读入 n 个点、m 条边的无向图。
g[] 存邻接表；vc 按顺序记录每条边的两个端点（用于最后输出）
c[] 记录每个点的颜色（0/1），-1 表示未访问。
从起点开始 DFS，把相邻点染成相反颜色。
若某条边的两个端点颜色相同（c[e] == c[s]），说明不是二分图，输出 NO 并退出
初始化颜色为 -1，从节点 1 用颜色 0 开始 DFS 染色（若 NO 会提前 exit）。
走到这里说明整张图是二分图（染色成功），输出 YES。
对每条边，输出一个比特：若 first 端点的颜色小于 second 端点颜色（即 0 < 1），输出 1，否则输出 0
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ii pair<int, int>
using namespace std;
constexpr int N = 2e5+5;
int c[N];
vector<int> g[N];
void dfs(int s, int col) {
    c[s] = col;
    for (int e : g[s]) {
        if (c[e] == -1) dfs(e,1-col);
        else { if (c[e] == c[s]) { cout << "NO\n"; exit(0); } }
    }
}

int n, m;
vector<ii> vc;
int main() {
    fast;
    cin >> n >> m;
    for (int i = 0, u, v; i < m; i++) {
        cin >> u >> v; g[u].push_back(v); g[v].push_back(u);
        vc.emplace_back(u,v);
    }
    fill_n(c,N,-1); dfs(1,0);
    cout << "YES\n";
    for (int i = 0; i < m; i++) cout << (c[vc[i].first] < c[vc[i].second]);
    return 0;
}