//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
以 1 为根做 DFS：

sz[x]：以 x 为根的子树大小（包含 x）。
g[x]：子树内所有结点到 x 的距离之和。
每个子结点子树内的点，到父结点 x 的距离 = 到子结点的距离 + 1，多出 sz[子]。
所以 g[x] = Σ g[子] + Σ sz[子]；而 Σ sz[子] = sz[x] - 1，再加 x 自身。代码用 g[x]+=sz[x]（即把 Σsz[子] + 1 合一）。
最终 g[1] = 整棵树所有点到根 1 的距离和
若当前中心在 x（距离和为 f[x]），把中心移动到相邻结点 y：
原来在 x 这边（x 侧、大小 n - sz[y]）的所有点，到 y 比到 x 各自多 1，贡献增加 (n - sz[y])。
原来在 y 的子树（大小 sz[y]）内的点，到 y 比到 x 各自少 1，贡献减少 sz[y]
遍历所有结点，取 f[i] 的最大值即为所求。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j) for(int i=0, i##_end_=(j); i<i##_end_; ++i)
#define ll long long
using namespace std;

constexpr int N = 2e5+5;

ll sz[N], g[N];
vector<int> e[N];
void dfs(int x, int fa) {
    sz[x] = 1;
    rep(i,e[x].size()) {
        if (e[x][i] == fa) continue;
        dfs(e[x][i], x);
        sz[x] += sz[e[x][i]]; g[x] += g[e[x][i]];
    }
    g[x] += sz[x];
}

ll f[N];
int n;
void dfs2(int x, int fa) {
    rep(i,e[x].size()) {
        if (e[x][i] == fa) continue;
        f[e[x][i]] = n+f[x]-2*sz[e[x][i]];
        dfs2(e[x][i],x);
    }
}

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

ll ans;
int main() {
    fast;
    n = rd();
    for (int i = 1, u, v; i < n; ++i) {
        u = rd(), v = rd(); e[u].push_back(v); e[v].push_back(u);
    }
    dfs(1,0); f[1] = g[1]; dfs2(1,0);
    for (int i = 1; i <= n; ++i) ans = max(ans,f[i]);
    write(ans);
    return 0;
}