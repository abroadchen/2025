//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
mp: 每个点的邻接多重集（可存重边），自动有序（对输出位序有利）。
ans: 存放欧拉路径结果
标准的 Hierholzer 递归：

取当前点 cur 的第一条邻接边指向的点 i。
删除双向边（从 cur 的邻接集删除 i，从 i 的邻接集删除 cur）——用 mp[i].find(cur) 定位删除。
递归进入 h(i)。
当 cur 所有边走完后，把 cur 压入 ans（后序压栈），最终 ans 逆序即欧拉路径
从某点出发 DFS，统计可到达的不同点数 tot，用于判断连通性
n 点数，a[], b[] 存边，vx 记录图中出现的不同顶点数
读入 n，以及 n-1 条边的 a 端和 b 端（a、b 分别用两个数组读入）
建图（无向多重边），同时对每条边要求 a[i] > b[i]（如果不是则直接输出 -1，这是一种输入约束检查）。
vx 下面取 mp.size() 作为顶点数
从最小点出发 DFS 统计可达点 tot，若 tot != vx（有孤立点不连通）则输出 -1，无欧拉路径
统计奇度顶点数 o（某点度数为 snd.size()，即邻接边数）。每次遇到奇度点更新起点 st（最后 st 停在最后一个奇度点）。
若奇度点数量既不是 0 也不是 2，则无欧拉路径，输出 -1
从起点 st 跑 Hierholzer。
若 ans 长度不等于 n（应为 n 个点）则输出 -1，否则输出欧拉路径。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 1e5+5;

map<int,multiset<int>> mp;
vector<int> ans;
void h(int cur) {
    while (!mp[cur].empty()) {
        int i = *mp[cur].begin();
        mp[cur].erase(mp[cur].begin());
        mp[i].erase(mp[i].find(cur));
        h(i);
    }
    ans.push_back(cur);
}

map<int,int> vis;
int tot;
void dfs(int cur) {
    if (!vis.contains(cur)) { vis[cur] = 1; tot++; } else return;
    for (auto j : mp[cur]) dfs(j);
}

int n, a[N], b[N], vx;
int main() {
    fast;
    cin >> n;
    rep(i,n-1) cin >> a[i];
    rep(i,n-1) cin >> b[i];
    rep(i,n-1) {
        if (a[i] > b[i]) return cout << "-1\n", 0;
        mp[a[i]].insert(b[i]); mp[b[i]].insert(a[i]);
    }
    vx = mp.size();
    int o = 0, st = mp.begin()->first;
    dfs(st);
    if (tot != vx) return cout << "-1\n", 0;
    for (auto &[fst, snd] : mp)
        if (snd.size()%2) { o++; st = fst; }
    if (o != 0 && o != 2) return cout << "-1\n", 0;
    h(st);
    if (ans.size() != n) return cout << "-1\n", 0;
    for (auto i : ans) cout << i << ' ';
    return 0;
}