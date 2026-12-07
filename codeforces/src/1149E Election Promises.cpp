//
// Created by Psy.C on 2026/12/6.
//

/**
真正学会的起点..
N=2e5+5：节点上限。
vis[]：DFS 访问标记。
f[u]：节点 u 的 SG 值（grundy 值）‍——核心。
e[u]：u 的邻接表（子节点，树）。
mp：临时的 map，标记"某 SG 值是否出现过"，用于求 mex
if (vis[u]) return; —— 已访问直接返回（防重）。
f[u] = 0; vis[u] = 1; —— 先初始化 SG 为 0，标记访问。
if (e[u].empty()) return; —— 叶子节点没有子节点，SG = 0 直接返回。
for (auto v : e[u]) dfs(v); —— 先递归算所有子节点的 SG（后序遍历）。
mp.clear(); —— 清空临时 map。
for (auto v : e[u]) mp[f[v]] = 1; —— 收集所有子节点的 SG 值，标记进 map。
while (mp[f[u]]) f[u]++; —— 求 mex（最小未出现的非负整数）‍：从 0 开始，只要当前 f[u] 在 map 出现过就 +1，直到找到一个未出现的值

n 节点数，m 边数。
w[i]：节点 i 的权值。
g[i]：第 i 层（SG 值 = i 的节点集合）的权值异或和。
G[i]：SG 值 = i 的节点列表。
读边 (u->v) 存进 e[u]。
e[0] 加入所有节点，从虚拟根 0 做整棵树的 DFS，一次算出所有节点的 SG 值 f[i]
对每个节点 i：g[f[i]] ^= w[i] 把权值异或进"其 SG 值那一组"，同时把节点加入 G[f[i]] 列表。
per(i,n) 从大到小（i=n..0）遍历 SG 值层级。
若 g[i] != 0：这一组异或非零 → 先手必胜，输出 "WIN"。这里 per 从高到低找最大非零异或组，这是博弈找必胜句柄（leading bit）的标准做法
int bit = 30; while (!(g[i]&(1<<bit))) bit--; —— 找 g[i] 的最高位（leading bit ≥0）。
遍历 G[i]（SG = i 的节点）：
若 w[u] 不含该最高位 1<<bit，跳过（continue）。
否则：修改 u 的权值：w[u] = g[i]^w[u]（把该组异或清零的关键操作，使 w[u] 翻转后能让异或归零）。
g[i] = 0：清空当前层异或。
再对 u 的每个子节点 v：若 g[f[v]] 非零，w[v] = g[f[v]] ^ w[v] 并清空 g[f[v]]。
输出所有修改后的 w[j]，返回。
若所有层异或都为零 → 输出 "LOSE"
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); i++)
#define per(i,n) for (int i=n; i>=0; i--)
using namespace std;

constexpr int N = 2e5+5;

bool vis[N];
int f[N];
vector<int> e[N];
map<int,bool> mp;
void dfs(int u) {
    if (vis[u]) return;
    f[u] = 0; vis[u] = 1;
    if (e[u].empty()) return;
    for (auto v : e[u]) dfs(v);
    mp.clear();
    for (auto v : e[u]) mp[f[v]] = 1;
    while (mp[f[u]]) f[u]++;
}
template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}

int n, m, w[N], g[N];
vector<int> G[N];
int main() {
    fast;
    read(n), read(m);
    rep(i,n) read(w[i]);
    rep(i,m) { int u, v; read(u), read(v); e[u].push_back(v); }
    rep(i,n) e[0].push_back(i); dfs(0);
    rep(i,n) g[f[i]] ^= w[i], G[f[i]].push_back(i);
    per(i,n) {
        if (g[i] == 0) continue;
        cout << "WIN\n";
        int bit = 30;
        while (!(g[i]&(1<<bit))) bit--;
        for (auto u : G[i]) {
            if (!(w[u]&(1<<bit))) continue;
            w[u] = g[i]^w[u]; g[i] = 0;
            for (auto v : e[u]) {
                if (!g[f[v]]) continue;
                w[v] = g[f[v]] ^ w[v]; g[f[v]] = 0;
            }
        }
        rep(j,n) cout << w[j] << ' ';
        cout << '\n'; return 0;
    }
    cout << "LOSE\n";
    return 0;
}