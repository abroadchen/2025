//
// Created by Psy.C on 2026/12/19.
//

/**
真正学会的起点..
v[i]：第 i 条边，id = 输入顺序，x,y = 端点，w = 权。
自带 < 运算符 → 可直接 sort
s1：构建 MST 用的并查集。
s2：后面"路径压缩跳缩"用的并查集
d 深度，f[x][i] 祖先，mx[x][i] 向上 2^i 步路径最大边权
标准 Kruskal。vis[i]=1 = 这条边在 MST 里，加入树结构 e
(a) 非树边答案
ans[v[i].id] = mx：非树边两端在树上的路径最大边权（mx 由 LCA 倍增带出），这就是它能替换的树边最大权。
(b) 树边覆盖更新（离线技巧）‍
枚举该非树边端点 v[i].x 和 v[i].y。
它影响的树边正好是从该点到 LCA 之间的那条链上的所有树边。
对链上每条树边 x：若还没被覆盖（mn[x] 还是 inf），就设为 v[i].w（因为边按权升序，第一个覆盖到它的就是最小权非树边）。
s2.merge(x, s2.find(l.f[x][0]))：把 x 向上合并到它的父节点——这样下一次再访问 x 时，s2.find(x) 直接跳回父，跳过已经填好 mn 的节点，实现 O(m·α) 的路径压缩加速。
每条树边 (x,y,w)，它在"链压缩"过程中会被其较深处端点（深度更大的那个）代表。
因为 mn 是在"较深处的节点"被写入的（每次 mn[x]=v[i].w 中 x 都是当前更深端），所以取 x、y 中深度更大的那个的 mn 值作为答案。
即：mn[较深端点] = 能替换这条树边的最小非树边权
按输入原顺序逐行输出每条边的答案
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ii pair<int,int>
using namespace std;

constexpr int N = 1e6+5, M = 21, inf = 1e9;

struct node {
    int id, x, y, w;
    bool operator<(const node &o) const { return w < o.w; }
} v[N];

int n;
struct DSU {
    int fa[N];
    void init() { iota(fa+1,fa+n+1,1); }
    void merge(int x, int y) { fa[x] = y; }
    int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }
} s1, s2;

vector<ii> e[N];
struct LCA {
    int d[N], f[N][M], mx[N][M];
    void init(int x=1, int fa=0) {
        f[x][0] = fa, d[x] = d[fa] + 1;
        for (int i = 1; i < M; i++) {
            f[x][i] = f[f[x][i-1]][i-1];
            mx[x][i] = max(mx[x][i-1],mx[f[x][i-1]][i-1]);
        }
        for (auto [nxt,w] : e[x])
            nxt != fa && (mx[nxt][0] = w, init(nxt,x), 0);
    }
    ii lca(int x, int y, int ans=0) {
        d[x] > d[y] && (swap(x,y),0);
        for (int i = 0; i < M; i++)
            (d[y]-d[x])>>i&1 && (ans=max(ans,mx[y][i]),y=f[y][i]);
        if (x == y) return {x,ans};
        for (int i = M-1; i >= 0; i--)
            f[y][i] != f[x][i] && (ans=max(ans,max(mx[x][i],mx[y][i])),x=f[x][i],y=f[y][i]);
        return {f[x][0],max(ans,max(mx[x][0],mx[y][0]))};
    }
} l;

int m, vis[N], mn[N], ans[N];
int main() {
    fast;
    cin >> n >> m; s1.init();
    rep(i,m) cin >> v[i].x >> v[i].y >> v[i].w, v[i].id = i;
    sort(v+1,v+m+1);
    rep(i,m) {
        int fx = s1.find(v[i].x), fy = s1.find(v[i].y);
        if (fx != fy) {
            s1.merge(fx,fy), vis[i] = 1;
            e[v[i].x].emplace_back(v[i].y,v[i].w);
            e[v[i].y].emplace_back(v[i].x,v[i].w);
        }
    }
    //从节点1做DFS+倍增预处理 s2: 每点指向自己的一个"向上跳"并查集
    l.init(1,0), s2.init();
    fill(mn+1,mn+n+1,inf);//mn[x] = 覆盖x的最小非树边权，初始无穷
    rep(i,m) if (!vis[i]) {
        int x = s2.find(v[i].x), y = s2.find(v[i].y);
        auto [lca,mx] = l.lca(v[i].x,v[i].y);
        ans[v[i].id] = mx;
        for (; l.d[x] > l.d[lca]; x = s2.find(x))
            mn[x] = v[i].w, s2.merge(x,s2.find(l.f[x][0]));
        for (; l.d[y] > l.d[lca]; y = s2.find(y))
            mn[y] = v[i].w, s2.merge(y,s2.find(l.f[y][0]));
    }
    rep(i,m) if (vis[i])
        ans[v[i].id] = mn[l.d[v[i].x]<l.d[v[i].y] ? v[i].y : v[i].x];
    rep(i,m) cout << ans[i] << '\n';
    return 0;
}