//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
f[p][q][mask]：能否用一次操作把 mask 的顶点连成含 p,q 的团
以点 st 为路径一端，DFS 扩展当前点集 z；凡是能从 st 出发、沿原图边把 z 里的点「串成一条链」的状态 [st][t][z] 都置 true。
意义：f[p][q][mask]=true 表示 mask 内这些点能形成一条从 p 到 q 的链（且链上一段操作可把它们全部连通成团）‍
根据记录的 [p][q][mask] 链还原一次操作中依次要加的具体边，写入 ans
dp[S]：覆盖点集 S 所需最少操作数。
从已覆盖 S（含 p,q）出发，在未覆盖集 t 里枚举子集 j，若 f[p][q][j] 可行（j 与 p,q 一次连通），则代价 ct[j]+1（j 内点 + 1），更新 dp[S|j] 并记录转移来源 a,b,c。
初始单点 dp=0
从全集倒推：每次由记录的 a,b,c 调用 solve 还原这一步加的边，累加到 ans。
输出总操作数 ans.size()，再逐条输出加的边（u v）

1<<(t-1)：把点 t 对应的二进制位设 1。
(1<<(t-1)) & w：检查点 t 是否在 w 里。
若点 t 不在 w 中（结果为 0），说明邻居 t 不是这条链要连的点，跳过
(1<<(t-1)) ^ w：把点 t 从 w 中移出（异或去掉这一位），得到"剩余还需要串的点集"。
f[t][v][剩余点集]：在 DFS 中记录过，表示能否从 t 串到 v 且恰好覆盖剩余点集。
若为 false（不存在这样的链），说明这条边 (u, t) 走下去走不通（保证后续链还能延续到头 v），跳过

初始 j = t：先取 t 本身（最大的子集）。
每次迭代：j = (j-1) & t，得到下一个子集。
循环条件 j：当 j 变成 0（空集）时结束，所以只遍历非空子集
j-1 会把 j 最低位的 1 变成 0，并把右边所有 0 都变成 1（类似借位）。
再 & t 把不在 t 里的位清零，保证结果始终是 t 的子集
w ^ (1 << (t-1)) 的作用：把点 t 从掩码 w 中移除（去掉这一位）

i：当前已覆盖点集（DP 的当前状态）。
j：本轮从"未覆盖集"里枚举出的、能与已覆盖点集一次连通的那个子集。
转移后的新状态是 i|j（把 j 并入已覆盖集）。
c[i|j] = j：记录这次加入的子集是 j
a[i|j] = p、b[i|j] = q：记录这次操作使用的端点 p、q（即在 DFS 里串成链的首尾点)
i ^ c[i]：从当前状态 i 中去掉这次加入的子集 c[i]，回到前一状态。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; ++i)
#define ii pair<int, int>
using namespace std;

constexpr int N = 20, M = 2e4+10;

vector<int> to[N];
int ct[M];//每个 bitmask 的 1 的个数
bool f[N][N][M];
void dfs(int now, int z, int st) {
    if (now == st && z) return;
    for (int i = 0, t; i < to[now].size(); i++) {
        t = to[now][i];
        if ((1<<(t-1))&z) continue;//已访问
        if (ct[z] == 1 && t == st) continue;//只有一点时回到起点无意义
        if (f[st][t][z]) continue;
        f[st][t][z] = 1;
        dfs(t,(1<<(t-1))|z,st);
    }
}

vector<ii> ans;
void solve(int u, int v, int w) {
    if (!w) { ans.emplace_back(u,v); return; }
    for (int i = 0, t; i < to[u].size(); i++) {
        t = to[u][i];
        if (!((1<<(t-1))&w)) continue;
        if (!f[t][v][(1<<(t-1))^w]) continue;
        ans.emplace_back(u,t);
        solve(t,v,w^(1<<(t-1)));
        return;
    }
}

int dp[M], n, m, t, a[M], b[M], c[M];
int main() {
    fast;
    cin >> n >> m; memset(dp,0x3f,sizeof(dp));
    rep(i,1,m) { int u, v; cin >> u >> v; to[u].push_back(v); to[v].push_back(u); }
    rep(i,1,(1<<n)-1) ct[i] = ct[i^(i&-i)]+1;
    rep(i,1,n) dfs(i,0,i);
    rep(i,0,n-1) dp[1<<i] = 0;
    rep(i,1,(1<<n)-1) rep(p,1,n) {
        if (!((1<<(p-1))&i)) continue;//i 中不包含点 p。
        rep(q,p,n) {
            if (!((1<<(q-1))&i)) continue;
            t = ((1<<n)-1)^i;
            for (int j = t; j; j = (j-1)&t) {
                if (!f[p][q][j]) continue;
                if (dp[i]+ct[j]+1 < dp[i|j]) {
                    dp[i|j] = dp[i] + ct[j] + 1;
                    a[i|j] = p, b[i|j] = q, c[i|j] = j;
                }
            }
        }
    }
    for (int i = (1<<n)-1; ct[i] > 1; i = i^c[i]) solve(a[i],b[i],c[i]);
    cout << ans.size() << '\n';
    rep(i,0,ans.size()-1) cout << ans[i].first << ' ' << ans[i].second << '\n';
    return 0;
}