//
// Created by Psy.C on 2026/12/1.
//

/**
真正学会的起点..
g[u]：原图邻接表（读入的原始边）。
e[u]：DFS 树边（后续用于拓扑处理）。
vis[u]：是否访问过（DFS 去重）。
fl[u]：当前递归栈标记（判断是否在栈中）。
ru[u]：入度（在 DFS 树边构成的新图中）
对每个未被 vis 访问的节点执行 DFS，生成一棵DFS 树（e 存储树边，ru 记录树入度）。
fl 用于判断 v 是否在当前递归栈中；不在栈中（!fl[v]）的边才作为树边加入——这保证了生成的树边不构成环，从而得到一个 DAG（有向无环图）
将所有树入度为 0 的节点（DFS 树的根/源点）压入栈 st
每次从栈顶取出两个候选节点 u、v，向评测程序提问 ? u v。
op = 0 表示 v 能到达 u（或从 u 出发经过 v）——保留 v，把 u 子树下的入度清零节点（e[u] 的后继）入栈。
op = 1 表示 u 能到达 v——保留 u，处理 v 的子树。
通过不断两两合并，利用拓扑关系把两条已知可达的链串联成一条更长的链
循环结束后栈中只剩一个节点，它就是所求——能经过图中所有节点的路径的起点，以 ! x 输出
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; ++i)
using namespace std;

constexpr int N = 1e5+10;

int vis[N], fl[N], ru[N];
vector<int> g[N], e[N];
void dfs(int u) {
    vis[u] = fl[u] = 1;
    for (int v : g[u]) {
        if (!fl[v]) e[u].push_back(v), ru[v]++;
        if (!vis[v]) dfs(v);
    }
    fl[u] = 0;
}

int n, m, st[N], tp;
int main() {
    fast;
    cin >> n >> m;
    rep(i,m) { int u, v; cin >> u >> v; g[u].push_back(v); }
    rep(i,n) if (!vis[i]) dfs(i);
    rep(i,n) if (!ru[i]) st[++tp] = i;
    while (tp > 1) {
        int u = st[tp-1], v = st[tp]; tp -= 2;
        cout << "? " << u << ' ' << v << endl;
        int op; cin >> op;
        if (op == 0) {
            st[++tp] = v;
            for (int i : e[u]) {
                ru[i]--;
                if (!ru[i]) st[++tp] = i;
            }
        } else {
            st[++tp] = u;
            for (int i : e[v]) {
                ru[i]--;
                if (!ru[i]) st[++tp] = i;
            }
        }
    }
    cout << "! " << st[1] << endl;
    return 0;
}