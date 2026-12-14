//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
标准欧拉线性筛，算 [1, n] 内所有质数存到 pr[1..cnt]。vis 标记合数
先筛到 n*3/2+1（保证覆盖到要找的质数范围）。
lower_bound(pr+1, pr+1+cnt, n) 二分找到第一个 ≥ n 的质数下标，m 就是那个质数。
（弱相关提示：贝尔特拉米定理保证 (n, 2n) 内必存在质数，所以 n*3/2 范围足够——这是该做法的正确性依据。）
先用 n 条边连成一个大环（1-2-…-n-1）。
再补 m-n 条弦，每条连接 i 与 i+n/2（跨越约半个环的顶点），使总边数 = n + (m-n) = m = 质数。
这样图仍是每点度 2（正则性），且连通。
n 顶点环（n 条边）+ (m-n) 条跨 n/2 的弦 = 边数恰好为不小于 n 的最小质数，且每点度=2、图连通。复杂度 O(n log log n)。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 1e5+5;

bool vis[N];
int pr[N], cnt;
void sieve(int n) {
    vis[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!vis[i]) pr[++cnt] = i;
        for (int j = 1; j <= cnt && i*pr[j] <= n; j++) {
            vis[i*pr[j]] = 1;
            if (i%pr[j] == 0) break;
        }
    }
}

int n;
int main() {
    fast;
    cin >> n; sieve(n*3/2+1);
    int m = pr[lower_bound(pr+1,pr+1+cnt,n)-pr];
    cout << m << '\n';
    rep(i,n-1) cout << i << ' ' << i+1 << '\n';
    cout << n << ' ' << 1 << '\n';
    rep(i,m-n) cout << i << ' ' << i+n/2 << '\n';
    return 0;
}