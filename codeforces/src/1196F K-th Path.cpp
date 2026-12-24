//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
邻接表（链式前向星）：h[st] 头节点，e[] 存边（ed=终点，nxt=下一条，v=边权）。
两个堆：
priority_queue<pt> q：Dijkstra 用的小根堆（pt 重载 < 让 val 小的优先）。
priority_queue<int,vector<int>,greater<>> qu：小根堆，存所有候选路径长度
稀疏子图顶点用 b[] 存（cnt 个），每次 Dijkstra 前把涉及顶点的 dis 重置为 inf。
dis[] 是该源点到各顶点的最短路
只加入边权最小的 min(m,k) 条边（双向）。
记录这些边涉及的不同顶点到 b[]（cnt 个），并去重（in 数组标记）。
对子图每个顶点 b[i] 做一次 Dijkstra，得到它到其他顶点 b[j]（j>i，避免重复）的最短路 dis，把这些最短路当"候选路径长度"塞进小根堆 qu。
为什么所有"两两最短路"就覆盖了前 k 小路径？因为前 k 小路径一定只经过这 ≥2k 个顶点，其长度就是某个源点到某点的最短路（或等于某条边）。
从堆顶连续 pop k-1 次，当前堆顶就是第 k 小的路径长度
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define int long long
using namespace std;

constexpr int N = 2e5+233, inf = 1e16;
struct edge { int ed, nxt, v; } e[N<<1];

int h[N], t;
void add(int st, int ed, int v) {
    ++t; e[t].ed = ed; e[t].nxt = h[st]; h[st] = t; e[t].v = v;
}
struct pt {
    int pos, val;
    bool operator<(const pt &o) const { return val > o.val; }
};
priority_queue<pt> q;
priority_queue<int,vector<int>,greater<>> qu;

int cnt, dis[N], b[N];
bool vis[N];
void dijkstra(int s) {
    for (int i = 1; i <= cnt; ++i) { dis[b[i]] = inf; vis[b[i]] = 0; }
    dis[s] = 0; q.push({s,0});
    while (!q.empty()) {
        int x = q.top().pos; q.pop();
        if (vis[x]) continue;
        vis[x] = 1;
        for (int i = h[x]; i; i = e[i].nxt) {
            int u = e[i].ed;
            if (dis[x] + e[i].v < dis[u]) {
                dis[u] = dis[x] + e[i].v;
                if (!vis[u]) q.push({u,dis[u]});
            }
        }
    }
}

struct node2 { int x, y, z; } z[N];
bool cmp(const node2 &x, const node2 &y) { return x.z < y.z; }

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

int n, m, k, in[N];
signed main() {
    fast;
    read(n, m, k);
    rep(i,m) read(z[i].x, z[i].y, z[i].z);
    sort(z+1,z+m+1,cmp);
    rep(i,min(m,k)) {
        add(z[i].x,z[i].y,z[i].z);
        add(z[i].y,z[i].x,z[i].z);
        if (!in[z[i].x]) b[++cnt] = z[i].x, in[z[i].x] = 1;
        if (!in[z[i].y]) b[++cnt] = z[i].y, in[z[i].y] = 1;
    }
    rep(i,cnt) {
        dijkstra(b[i]);
        for (int j = i+1; j <= cnt; ++j) qu.push(dis[b[j]]);
    }
    rep(i,k-1) qu.pop();
    cout << qu.top() << '\n';
    return 0;
}