//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
读入 n 个点、m 条无向边（距离 1），Floyd 求任意两点最短距离 d[i][j]
S 个舰船：所在位置、攻击 a、航程 f、收益 p（这里的 p 是"花费"/惩罚，因为后面 val = g - p）。
B 个基地：位置、防御 d、奖励 g。
都按位置x 存进 sv[x] / bv[x]
对每个位置 i 的基地按防御 d 升序排序，并做前缀最大值 pre[i][j] = max_{0..j} g。这样 pre[i][j] = "防御 ≤ bv[i][j].d 的基地中的最大奖励"
对每个舰船，枚举它能到达的位置 j（航程 f 内 d[i][j]≤f），在该位置的基地里二分找防御 ≤ 攻 a 的最后一个，取其 pre 前缀最大值作为奖励，再减去舰船花销 p，得到净收益 val[id] = 最大奖励 - p。取所有可达位置中的最大者。
如果 val[id] < 0（没得赚），则置为 -inf（后面不选它）
每个舰船是一个"点"，其权值为 val[id]。
F(u) 给点分配 id 并建边：val≥0 时连 s，val<0 时连 t（权为绝对值），这是最大权闭合子图的标准建图。
读入 m 条约束边，用 inf 容量连起来（表示"选 u 必须选 v"之类的依赖）。
跑 Dinic 最大流得到 min_cut（最小割）。
答案 = 所有正权之和 - 最小割，即最大权闭合子图的值
*/
#include <bits/stdc++.h>
#define ll long long
using namespace std;

template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}

template<typename T,typename... Args>
void read(T& t,Args&... args) {
    read(t); read(args...);
}
template<typename T>
void chkmn(T &x, T y) { x = min(x, y); }
template<typename T>
void chkmx(T &x, T y) { x = max(x, y); }

const ll inf = 1e18;
int n, m;
int S, B;
int d[105][105];
struct spaceship { int a, f, p, id; };
vector<spaceship> sv[105];
struct base { int d, g; };
vector<base> bv[105];
vector<int> pre[105];
ll val[100020];
int s, t;
int tot;
struct edge {
    int v;
    ll w;
    int inv;
};
vector<edge> a[2020];
int dis[2020];
int cur[2020];
ll min_cut;
void add(int u, int v, ll w) {
    int Su = a[u].size(), Sv = a[v].size();
    a[u].push_back({v, w, Sv});
    a[v].push_back({u, 0, Su});
}
bool bfs(int s, int t) {
    memset(dis, -1, sizeof(dis));
    memset(cur, 0, sizeof(cur));
    queue<int> q; q.push(s); dis[s] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [v, w, j] : a[u])
            if (dis[v] < 0 && w > 0) { dis[v] = dis[u] + 1; q.push(v); }
    }
    return ~dis[t];
}
ll dfs(int u, int t, ll flow) {
    if (u == t) return flow;
    for (int i = cur[u]; i < a[u].size(); i++) {
        auto [v, w, j] = a[u][cur[u] = i];
        if (dis[v] == dis[u] + 1 && w > 0) {
            ll tmp = dfs(v, t, min(w, flow));
            if (tmp) return a[u][i].w -= tmp, a[v][j].w += tmp, tmp;
            dis[v] = -1;
        }
    }
    return 0;
}
void dinic() {
    ll flow = 0;
    while (bfs(s, t))
        while (flow = dfs(s, t, inf))
            min_cut += flow;
}
int id[100020];
int F(int u) {
    if (!id[u]) {
        id[u] = ++tot;
        if (val[u] >= 0) add(s, id[u], val[u]);
        else add(id[u], t, -val[u]);
    }
    return id[u];
}
int main() {
    read(n, m);
    memset(d, 0x3f, sizeof(d));
    for (int i = 1; i <= n; i++) d[i][i] = 0;
    while (m--) {
        int u, v; read(u, v);
        d[u][v] = d[v][u] = 1;
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) chkmn(d[i][j], d[i][k] + d[k][j]);
    read(S, B, m);
    for (int i = 1; i <= S; i++) {
        int x, a, f, p; read(x, a, f, p);
        sv[x].push_back({a, f, p, i});
    }
    for (int i = 1; i <= B; i++) {
        int x, d, g; read(x, d, g);
        bv[x].push_back({d, g});
    }
    for (int i = 1; i <= n; i++) {
        ranges::sort(bv[i], [&](base a, base b){ return a.d < b.d; });
        pre[i].resize(bv[i].size());
        for (int j = 0; j < bv[i].size(); j++) {
            pre[i][j] = -1;
            if (j) pre[i][j] = pre[i][j - 1];
            chkmx(pre[i][j], bv[i][j].g);
        }
    }
    for (int i = 1; i <= n; i++) {
        for (auto [a, f, p, id] : sv[i]) {
            val[id] = -inf;
            for (int j = 1; j <= n; j++) {
                if (d[i][j] > f) continue;
                int pos = partition_point(bv[j].begin(), bv[j].end(),
                                          [&](base x){ return x.d <= a; }) - bv[j].begin() - 1;
                if (pos == -1) continue;
                if (pos >= 0) chkmx(val[id], (ll)pre[j][pos] - p);
            }
        }
    }
    ll ans = 0;
    for (int i = 1; i <= S; i++)
        if (val[i] >= 0) ans += val[i];
    s = ++tot, t = ++tot;
    while (m--) {
        int u, v; read(u, v);
        add(F(u), F(v), inf);
    }
    dinic();
    cout << ans - min_cut << '\n';
    return 0;
}