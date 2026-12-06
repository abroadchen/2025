//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
a[i][j]：n×n 偏好矩阵，a[i][j]=元素 i 对元素 j 的偏好值。
pos[i]：i 在当前候选列表 g[i] 中走到第几个。
nxt[i]：匹配关系——元素 i（或 i+n）与谁匹配（nxt[x] 为 x 的伴侣）。
rk[i][j]：在列 i 的视角里 j 的排名
重置 pos、nxt。
对每个元素 i，把它的候选列表 g[i]（所有 j）按偏好升序排序（a[i][x] < a[i][y]）；^op 表示 op=1 时取反 → 变成降序。这用来支持两种匹配方向
对每一列 i，把所有行按 a[x][i] 排序（i 视角里 x 的偏好排名），存入 rk[i][x]（排名，1 最好）。
这样每个元素 i 既知道"我偏好谁"（g[i] 排序），也知道"谁偏好我"（rk）

先对 t（即所有候选 1..n）按 a[x][i] 排序，得到"在元素 i 的视角里，候选从好到差的顺序"。
t[0] 是 i 最偏好的，t[1] 次之……排序后 t 的下标顺序就是偏好顺序。
rk[i][t[j]] = j+1 就是把"第 j 好的候选记录它的名次 = j+1"存到 rk[i][候选] 里。
所以 rk[i][x] 表示：元素 x 在元素 i 心目中的偏好名次（1 = 最好，n = 最差），是一个1-based 的排名表


Gale–Shapley 稳定婚姻算法：
左侧节点用编号 1..n（u），右侧节点用编号 n+1..2n（v+n）。
u 依次向它在 g[u] 中最偏好的右侧节点 v+n 求婚：
若 v+n 目前空（!nxt[v+n]），或 v+n 认为 u 比它当前伴侣 nxt[v+n] 更好（rk[v][nxt[v+n]] > rk[v][u]，排名数字更小 = 更好），则：
把 v+n 的旧伴侣踢掉（nxt[nxt[v+n]]=0），若旧伴侣存在则重新入队 q。
把 u 与 v+n 配对：nxt[v+n]=u, nxt[u]=v+n。
否则 u 被拒，继续尝试下一个候选 pos[u]++。
外层 while(!nxt[u])：u 一旦匹配成功就退出；被踢掉的人重回队列继续求婚。
最终得到一个稳定匹配：每个左右节点都有一一对应且无"互补偏好的不稳定对"

读入 n×n 矩阵 a。
输出 B，读裁判返回的 s——若为 'D'，把整个矩阵取负（翻转偏好方向）。
读入初始 x，调用 solve(x > n)：
x > n 表示起始元素属于右半区（n+1..2n），此时 op 不同，偏好排序方向取反，保证算法从正确一侧推进。
输出 x 的匹配伴侣 nxt[x]。
循环读 x，每个输出其 nxt[x]，直到读到 -1 结束
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 55;

int pos[N], nxt[N<<1], n, a[N][N], rk[N][N];
queue<int> q;
vector<int> g[N], t;
void solve(int op) {
    memset(pos,0,sizeof(pos));
    memset(nxt,0,sizeof(nxt));
    rep(i,n) {
        q.push(i); g[i].clear();
        rep(j,n) g[i].push_back(j);
        ranges::sort(g[i], [&](int x, int y) {
            return (a[i][x] < a[i][y]) ^ op;
        });
    }
    rep(i,n) {
        t.clear();
        rep(j,n) t.push_back(j);
        ranges::sort(t, [&](int x, int y) {
            return (a[x][i] > a[y][i]) ^ op;
        });
        for (int j = 0; j < n; j++) rk[i][t[j]] = j+1;
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        while (!nxt[u]) {
            int v = g[u][pos[u]++];
            if (!nxt[v+n] || rk[v][nxt[v+n]] > rk[v][u]) {
                nxt[nxt[v+n]] = 0;
                if (nxt[v+n]) q.push(nxt[v+n]);
                nxt[v+n] = u, nxt[u] = v+n;
            }
        }
    }
}

int m;
char s[5];
int main() {
    fast;
    cin >> m;
    while (m--) {
        cin >> n;
        rep(i,n) rep(j,n) cin >> a[i][j];
        cout << "B" << endl;
        cin >> s;
        if (s[0] == 'D') { rep(i,n) rep(j,n) a[i][j] = -a[i][j]; }
        int x; cin >> x; solve(x > n);
        cout << nxt[x] << endl;
        cin >> x;
        while (~x) cout << nxt[x] << endl, cin >> x;
    }
    return 0;
}