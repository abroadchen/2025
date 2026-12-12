//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
c[i][j]: 第 i 个数的第 j 位是否为 1
把每个数拆成二进制位存入 c[i][j]。
g[i][j] = 在位置 i 之前(即位置 i-1 及更早)最后一个"第 j 位为 1"的位置;若 i-1 这位是 1 则就是 i-1,否则沿用前面的。
通俗讲:g[i][j] 是 i 左边最近的、第 j 位为 1 的元素下标
f[i][j] 语义:以位置 i 结束,在所有"路径终点能通过与含第 j 位的位置相连"的情况下,能到达的最靠左的位置下标。
转移:对当前数 i 的每一位 k(它含第 k 位),找到左边最近含第 k 位的数 x(即 g[i][k])。由于 x 和 i 的第 k 位都为 1 → a[x] & a[i] != 0,所以 i 可以从 x 一步到达。
于是凡是能到达 x 的路径(用 f[x][j] 表示),也就能到达 i;
若 x 本身含第 j 位,则 x 自身也可作为起点,f[i][j] 更新为 x。
取 max(即尽量取靠左的可达点)。
这一 DP 的要点是:通过"公共比特位"来连通,节点间边 = "存在某一位两边都是 1"。
对查询 [l, r]:枚举第 i 位。
若起点 l 含第 i 位(c[l][i]),且 f[r][i] >= l(说明从 r 沿含第 i 位的路径,能延展到的最靠左可达位置 ≥ l,即能覆盖/触及 l):
则说明存在从 l 到 r 的合法 AND 连接路径 → ans = 1。
输出 "Shi"(是/Yes)或 "Fou"(否/No)。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 3e5+5, M = 22, K = 20;

bool c[N][M];
void init(int k, int x) {
    rep(i,K) {
        if (x&1) c[k][i] = 1;
        x>>=1;//依次取出第 1..K 位
    }
}
int n, m;
void rd() {
    cin >> n >> m;
    rep(i,n) { int x; cin >> x; init(i,x); }
}

int g[N][M], f[N][M];
int main() {
    fast;
    rd();
    rep(i,n) rep(j,K) {
        if (c[i-1][j]) g[i][j] = i-1;
        else g[i][j] = g[i-1][j];
    }
    rep(i,n) rep(j,K) {
        rep(k,K) if (c[i][k]) {//枚举当前数含第 k 位
            int x = g[i][k];//左边最近一个含第 k 位的数
            f[i][j] = max(f[i][j],f[x][j]);
            if (c[x][j]) f[i][j] = max(f[i][j],x);
        }
    }
    while (m--) {
        int l, r; cin >> l >> r;
        int ans = 0;
        rep(i,K) if (c[l][i] && f[r][i] >= l) ans = 1;
        if (ans) cout << "Shi\n"; else cout << "Fou\n";
    }
    return 0;
}