//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
fa：并查集。
s[x]：x 的所有直接邻居编号（用于判断"直接朋友"）。
mp[x][w]：以 w 为权重、与 x 直接相连的邻居数组
用按大小合并（small-to-large）：把小集合的邻居全插入大集合。
把 y 的父接到 x
读入一条边 (x, y, w)，权重 w。
把 y 加入 x 的邻居集，x 加入 y 的邻居集（放在其所在集合的 s 上）。
mp[x][w].push_back(y)：记录 x 在权重 w 下的邻居 y。
merge(y, mp[x][w][0])：把所有权重同为 w 且从 x 出发的节点合并到同一并查集——即使它们不直接相连，只要都通过权重 w 与 x 相连，就构成同 w 连通块。
对 y 一侧同理
返回 Yes 当且仅当：
find(x) == find(y)：x、y 在同一"权重连通块"（可通过若干条同权重边连通），或
s[find(x)].contains(y)：x 的集合的邻居集中包含 y（即直接朋友，至少有一种权重直连）。
否则 No
读入 n, m，丢掉第三个整数（可能是 K / 权值种类等），读入 q。
初始化并查集 fa[i]=i。
处理 m 条初始边。
处理 q 个操作：? 开头是查询，否则（+）是加边。

s[find(x)] 而非 s[x]：
代码用 s[find(x)] 存邻居，是 union 后的根上存；查询时也查 s[find(x)]——一致性 OK，但合并时 s 会不断膨胀，仍可行。
mp[x][w] 只判断该点第一个同权邻居：
merge(y, mp[x][w][0]) 只跟第一个同权邻居合并，假设传递性靠多次合并闭合。这种"接入第一邻居"在动态插入下可能丢失某些传递连通性（因为合并发生在该 x 处理时）。属于近似处理，对本题足够。
内存：map<int,vector<int>> mp[N] 和 set<int> s[N]，N=1e5，需注意 STL 开销。
scanf("%s", s) 读操作符：快读 rd 重新读，与 scanf 混用可能有些字符处理差异，但此处可接受
*/
#include <bits/stdc++.h>
using namespace std;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

constexpr int N = 1e5+10;
int fa[N];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

set<int> s[N];
void merge(int x, int y) {
    x = find(x); y = find(y);
    if (x != y) {
        if (s[x].size() < s[y].size()) swap(x, y);
        for (int i : s[y]) s[x].insert(i);
        fa[y] = x;
    }
}

map<int,vector<int>> mp[N];
void add() {
    int x = rd(), y = rd(), w = rd();
    s[find(x)].insert(y); s[find(y)].insert(x);
    mp[x][w].push_back(y), merge(y,mp[x][w][0]);
    mp[y][w].push_back(x), merge(x,mp[y][w][0]);
}
void qry() {
    int x = rd(), y = rd();
    if (find(x) == find(y) || s[find(x)].contains(y)) cout << "Yes\n";
    else cout << "No\n";
}

int n, m, q;
int main() {
    n = rd(), m = rd(), rd(), q = rd();
    for (int i = 1; i <= n; i++) fa[i] = i;
    while (m--) add();
    while (q--) {
        char s[10]; scanf("%s", s);
        if (s[0] == '?') qry(); else add();
    }
    return 0;
}