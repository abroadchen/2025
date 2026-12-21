//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
给定无向图（n 个点、m 条边）。要求删除尽量多的边，使得最终剩余的边数不超过 ⌈(n+m+1)/2⌉ 的某个上界约束，且要保证每个点的剩余度数不低于它的"下界"
即每个点剩余度数 deg_remaining[i] ≥ ⌈deg_original[i]/2⌉（近似一半），且总剩余边 ≤ (n+m+1)/2。需要删除 num = m - (n+m+1)/2 条边
若 num ≤ 0，说明无需删边（原边数已经 ≤ 目标），直接原样输出所有边。
重新定义 deg[i] = 原度 - ⌈原度/2⌉ = ⌊原度/2⌋，表示 每个点"还能容忍被删掉的边数"（删掉 ≤ ⌊deg/2⌋ 条，剩余仍 ≥ ⌈deg/2⌉）。
用一个大根堆 q（node 比较器是 val > o.val 即按 val 降序，val 就是 deg），每次取当前剩余可删边数最大的点
每次挑可删额度最大的点 x（它最"富余"，删它边最不伤其它点）。
把 x 的邻居按 deg 降序排，优先删向可删额度大的邻居的边。
每条边被删时，两端点的 deg（可删额度）各 -1，同时 num（还需删的边数）-1。
删除前提：两端点都还有可删额度（deg > 0）。
直到删满 num 条边或某点额度耗尽
输出剩余边数 (n+m+1)/2 和所有未被删除的边
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

constexpr int N = 1e6+5;

struct node {
    int val, id;
    bool operator<(const node &o) const { return val > o.val; }
};

int deg[N];
struct vtx {
    int v, id;
    bool operator<(const vtx &o) const { return deg[v] > deg[o.v]; }
};
vector<vtx> g[N];
priority_queue<node> q;
bool del[N];
int u[N], v[N];
int main() {
    fast;
    int n = rd(), m = rd();
    rep(i,m) {
        u[i] = rd(), v[i] = rd();
        g[u[i]].push_back({v[i],i});
        g[v[i]].push_back({u[i],i});
        deg[u[i]]++, deg[v[i]]++;
    }
    int num = m-(n+m+1)/2;
    if (num <= 0) {
        cout << m << '\n';
        rep(i,m) cout << u[i] << ' ' << v[i] << '\n';
        return 0;
    }
    rep(i,n) { deg[i] = deg[i] - (deg[i]+1)/2; q.push({deg[i],i}); }
    while (num > 0) {
        int x = q.top().id;
        if (deg[x] <= 0) { q.pop(); continue; }
        q.pop();
        sort(g[x].begin(), g[x].end());
        for (int i = 0; i < g[x].size(); i++) {
            if (del[g[x][i].id]) continue;//边已删过
            int y = g[x][i].v;
            if (deg[y] <= 0) break;//邻居不能再删了，停止
            //删这条边 两端可删额度各-1，待删边数-1
            del[g[x][i].id] = 1; deg[x]--, deg[y]--, num--;
            if (deg[y] > 0) q.push({deg[y],y});
            if (deg[x] <= 0 || num <= 0) break;
        }
    }
    cout << (n+m+1)/2 << '\n';
    rep(i,m) if (del[i] == 0) cout << u[i] << ' ' << v[i] << '\n';
    return 0;
}