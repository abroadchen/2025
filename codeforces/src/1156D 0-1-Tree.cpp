//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
fa[2][N] 和 sz[2][N] 是两套独立的并查集，分别用于边类型 0 和 1。
find 带路径压缩，merge 带按大小合并（手动加到 y 上）
每个节点初始独立，sz[id][i] 记录该块大小（节点数）
读入每条边的两端 u,v 和标记 id，按 id 对应并查集合并。
部分1（只对根节点 i 累加一次）‍：对每个连通块（0 块或 1 块），内部任选两个不同节点的有序对数为 sz*(sz-1)。这类(u,v)它们之间的路径全为同一颜色（全 0 或全 1）。
部分2（每个节点 i 累加）‍：(sz0-1)*(sz1-1)，其中 sz0 = sz[0][find(0,i)] 是 i 沿"全 0 边"可达的节点数；sz1 是 i 沿"全 1 边"可达的节点数。减去自身后相乘，就是以 i 为中心的"既有 0 向外、又有 1 向外"的三元组（i 与一个 0 侧节点形成的对、以及 i 与一个 1 侧节点形成的对）的组合数。
对 ans 的语义理解：它最终累加的是每个节点"前后缀组合" ∑(deg0*deg1) + 各同色块的内部有序对。整体对应题目所求的某种合法三元组数量
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define ll long long
using namespace std;

constexpr int N = 2e5+10;

int fa[2][N];
int find(int id, int x) { return fa[id][x] == x ? x : fa[id][x] = find(id,fa[id][x]); }

int sz[2][N];
void merge(int id, int x, int y) {
    x = find(id,x), y = find(id,y);
    if (x != y) { fa[id][x] = y; sz[id][y] += sz[id][x]; }
}

void solve() {
    int n; cin >> n;
    rep(i,n) fa[0][i] = fa[1][i] = i, sz[0][i] = sz[1][i] = 1;
    rep(i,n-1) { int u, v, id; cin >> u >> v >> id; merge(id,u,v); }
    ll ans = 0;
    rep(i,n) {
        if (fa[0][i] == i) ans += 1ll*sz[0][i]*(sz[0][i]-1);
        if (fa[1][i] == i) ans += 1ll*sz[1][i]*(sz[1][i]-1);
        ans += 1ll*(sz[0][find(0,i)]-1)*(sz[1][find(1,i)]-1);
    }
    cout << ans << '\n';
}

int main() {
    fast;
    solve();
    return 0;
}