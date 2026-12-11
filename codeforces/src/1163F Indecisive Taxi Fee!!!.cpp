//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
P[3]：三个不同的大质数，用于"三哈希"求路径方案数，降低碰撞概率。
d1[]：从源点 1 出发的最短路（Dijkstra 正向）。
dn[]：从汇点 n 出发的最短路（Dijkstra 反向）。
s1[u][k]：到达 u 的最短路径方案数（模 P[k]），从 1 出发方向。
sn[u][k]：从 u 出发到达 n 的最短路径方案数（模 P[k]）。
tree/tag：线段树，存"替代路径"最小长度。
cl[u]：顶点 u 在必经边主链上的层号。
ev[e]：边 e 若是必经边，其主链层号。
cut[e]：边 e 是否为必经边（所有 1→n 最短路都经过的边）。
nxt[u]：图邻接表（含边 id、权值）。
swp[u]：从 1 出发的最短路推进边（满足 d1[to]==d1[u]+w）。
iwp[u]：逆向推进边（对应反向拓扑用）
参数 t 在本代码里没用上（仅用于区分语义），实际是标准堆优化 Dijkstra。
调用两次：dijstra(1,n,d1) 和 dijstra(n,1,dn)。
之后构造最短路 DAG：d1[to] == d1[i]+w 的边被选入
swp[i]：所有能构成从 1 出发最短路的出边。
iwp[j.to]：对应的反向边（用于反向拓扑）。
i1[j.to]：正向入度（节点经最短路边被到达的次数）。
in[i]：逆向入度计数
正向计数 s1（从 1 到各点）
拓扑序累加方案数：方案(到x) = Σ 方案(到其最短路前驱)。
同时用 i1 作为"待处理入度"，处理完所有前驱才入队（即拓扑排序）。
反向计数 sn（从各点到 n）
从 n 反向拓扑，累加"从 p 到 n 的方案数"到前驱 i.to。
边 (i→j)（j=v.to）为必经边 ⟺ 所有 1→n 最短路都经过它。
判断：经过该边的方案数 = 总最短路方案数，即 s1[i] * sn[j] == s1[n]（对三种模均成立）。
s1[n] 是从 1 到 n 的最短路总方案数。若某必经边方案数等于总数，说明没有其他路径能绕过，故为必经。
三个哈希同时成立才保留 cut=1，否则置 0
cl[u] = 顶点 u 在必经边主链上的层号（从 1 开始）。
cx = 主链总层数。
ev[i.id] = 边 i 若是必经边，则记录它到达节点所在层。
沿 swp（最短路推进边）递归；必经边增加深度、非必经边不增深。
调用 dfs(1,1) 得到主链。
对每条非必经边 (u,v,w)：它可以在主链上"搭桥"，替换掉主链上从 cl[u] 到 cl[v] 区间的必经边。
经过这条边从 1 到 n 的路径长度 = d1[u] + w + dn[v]。
将这一长度做区间取 min 更新到 [cl[u], cl[v]-1]（线段树区间覆盖）。
这样，对于必经边链上每一层 d，query(d) 就是"当第 d 层必经边失效（被改权值）后，绕道最短长度"。

pushup：父节点取两子 min。
upd：打上懒标记，同时更新 tree 和 tag 为 min。
pushdown：下传懒标记。
modify：区间取 min 更新。
query：单点求值（沿路下传标记后取叶子值）

把第 t 条边 (u,v) 权值改为 x：
若原边变长/或改后选择走它：经过这条边的新路径长度 = min( d1[u]+x+dn[v], d1[v]+x+dn[u] )（双向取小）。
若不经过这条边：
若边 t 是非必经边（ev[t]==0）：最短路不必然走它，替代就是原来从 1 到 n 的最短路 dn[1]。
若边 t 是必经边（ev[t]!==0）：必须绕开它，替代值 = query(ev[t])（线段树里已存好绕开该层的最优替代）。
最终答案 = min(走该边, 绕开它)
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int M = 201000;
int n, m, q;
struct node { int to, id; ll val; } ed[M];
bool operator<(node a, node b) { return a.val > b.val; }
const ll P[3] = {998244353, 1000000007, 1999999973}, inf = LONG_LONG_MAX;
ll d1[M], dn[M], s1[M][3], sn[M][3], tree[M << 2], tag[M << 2], tt;
int i1[M], in[M], cl[M], cx, ev[M];
bool cut[M];
vector<node> nxt[M], swp[M], iwp[M];
inline void dijstra(int s, int t, ll *d) {
    priority_queue<node> q;
    d[s] = 0, q.push({s, -1, d[s]});
    while (!q.empty()) {
        auto v = q.top(); q.pop();
        if (v.val != d[v.to]) continue;//跳过过期的堆项
        int p = v.to;
        for (auto i : nxt[p])
            if (d[i.to] > d[p] + i.val)
                d[i.to] = d[p] + i.val, q.push({i.to, -1, d[i.to]});
    }
}
queue<int> qu;
void dfs(int n, int d) {
    if (cl[n]) return;
    cx = max(cx, cl[n] = d);
    for (auto i : swp[n])
        cut[i.id] ? (ev[i.id] = d, dfs(i.to, d + 1)) : dfs(i.to, d);
}
#define lc (n << 1)
#define rc (n << 1 | 1)
#define mid (l + r >> 1)
inline void pushup(int n) { tree[n] = min(tree[lc], tree[rc]); }
inline void upd(int n, ll v) { tree[n] = min(tree[n], v), tag[n] = min(tag[n], v); }
inline void pushdown(int n) { upd(lc, tag[n]), upd(rc, tag[n]), tag[n] = inf; }
void modify(int n, int l, int r, int dl, int dr, ll v) {
    if (l == dl && r == dr) return upd(n, v);
    pushdown(n);
    if (dr <= mid) modify(lc, l, mid, dl, dr, v);
    else if (dl > mid) modify(rc, mid + 1, r, dl, dr, v);
    else modify(lc, l, mid, dl, mid, v), modify(rc, mid + 1, r, mid + 1, dr, v);
    pushup(n);
}
ll query(int n, int l, int r, int u) {
    if (l == r) return tree[n];
    pushdown(n);
    if (u <= mid) return query(lc, l, mid, u);
    return query(rc, mid + 1, r, u);
}
int main() {
    scanf("%d%d%d", &n, &m, &q);
    memset(d1, 0x3f, sizeof(d1)), memset(dn, 0x3f, sizeof(dn));
    memset(tree, 0x3f, sizeof(tree)), memset(tag, 0x3f, sizeof(tree));
    for (int i = 1, u, v, w; i <= m; i++) scanf("%d%d%d", &u, &v, &w), nxt[u].push_back({v, i, w}), nxt[v].push_back({u, i, w}), ed[i] = {u, v, w};
    dijstra(1, n, d1), dijstra(n, 1, dn);
    for (int i = 1; i <= n; i++)
        for (auto j : nxt[i])
            if (d1[j.to] == d1[i] + j.val) swp[i].push_back(j), iwp[j.to].push_back({i, j.id, j.val}), i1[j.to]++, in[i]++;
    s1[1][0] = s1[1][1] = s1[1][2] = 1, qu.push(1);
    while (!qu.empty()) {
        int p = qu.front(); qu.pop();
        for (auto i : swp[p]) {
            for (int j = 0; j < 3; j++) s1[i.to][j] = (s1[i.to][j] + s1[p][j]) % P[j];
            if (!(--i1[i.to])) qu.push(i.to);
        }
    }
    sn[n][0] = sn[n][1] = sn[n][2] = 1;
    for (int i = 1; i <= n; i++)
        if (!in[i]) qu.push(i);
    while (!qu.empty()) {
        int p = qu.front(); qu.pop();
        for (node i : iwp[p]) {
            for (int j = 0; j < 3; j++) sn[i.to][j] = (sn[i.to][j] + sn[p][j]) % P[j];
            if (!(--in[i.to])) qu.push(i.to);
        }
    }
    for (int i = 1; i <= n; i++) {
        for (auto v : swp[i]) {
            int j = ((cut[v.id] = 1), v.to);
            for (int k = 0; k < 3; k++)
                if (s1[i][k] * sn[j][k] % P[k] != s1[n][k]) cut[v.id] = 0;
        }
    }
    dfs(1, 1);
    for (int i = 1; i <= m; i++)
        if (cl[ed[i].to] && cl[ed[i].id] && !cut[i]) {
            if (cl[ed[i].to] == cl[ed[i].id]) continue;
            if (cl[ed[i].to] > cl[ed[i].id]) swap(ed[i].to, ed[i].id);
            modify(1, 1, cx - 1, cl[ed[i].to], cl[ed[i].id] - 1, d1[ed[i].to] + dn[ed[i].id] + ed[i].val);
        }
    for (int i = 1, t, x; i <= q; i++)
        scanf("%d%d", &t, &x), tt = min(d1[ed[t].to] + dn[ed[t].id] + x, dn[ed[t].to] + d1[ed[t].id] + x),
                               printf("%lld\n", ev[t] ? min(tt, query(1, 1, cx - 1, ev[t])) : min(tt, dn[1]));
    return 0;
}