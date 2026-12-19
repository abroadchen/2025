//
// Created by Psy.C on 2026/12/19.
//

/**
真正学会的起点..
e[1] 是特殊边（被排除在排序之外，单独处理）。
fa 用于 Kruskal 并查集判环。
cnt 记录当前已加入的边数
读入 n 个点、m 条边。e[1] 是第一条边（特殊边）
每个点自成一个集合。
只对 e[2] 到 e[m] 排序，e[1]（特殊边）被排除在排序之外，权值从小到大
外层遍历已排序的边（权从小到大），最多加 n-1 条边。
用并查集合并，跳过成环的边（标准的 Kruskal 选边）。
关键判断：每加入一条边后，检查特殊边 e[1] 的两个端点是否已经被连通了（find(e[1].u)==find(e[1].v)）。
一旦连通，立刻输出当前刚加入边的权值 e[i].val 并结束程序
如果循环结束了还没连通（即加满这些边仍无法让 e[1] 两端连通，或选边未够），输出 inf（1e9，表示不可行/无穷）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 1e6+5, inf = 1e9;
struct node { int u, v, val; } e[N];
bool cmp(node i, node j) { return i.val < j.val; }
int fa[N];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

int n, m, cnt;
int main() {
    fast;
    cin >> n >> m;
    rep(i,m) cin >> e[i].u >> e[i].v >> e[i].val;
    rep(i,n) fa[i] = i;
    sort(e+2,e+1+m,cmp);
    for (int i = 2; i <= m && cnt < n-1; i++) {
        int u = e[i].u, v = e[i].v;
        if (find(u) == find(v)) continue;
        fa[find(u)] = find(v); cnt++;
        if (find(e[1].u) == find(e[1].v)) {
            cout << e[i].val << '\n';
            return 0;
        }
    }
    if (cnt < n-1) cout << inf;
    return 0;
}