//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
n 个点,输入 n-1 条边(说明输入是一棵树,边数 = 点数 - 1);
t[u]++、t[v]++:对每条边的两个端点度数 +1,所以 t[x] 统计的是点 x 的度数;
ans 初始为 n,每读一条边把 ans 乘以 t[u]、t[v](取模 mod)
每读到一条边 (u,v),ans 就乘上这两个端点到目前为止(含本次)的度数。
每边贡献 t[u] × t[v];
所有边连乘后:ans = n × ∏_边(t[端点1]×t[端点2]),全程取模
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 2e5+5, mod = 998244353;
int n, t[N];
int main() {
    fast;
    cin >> n;
    ll ans = n;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v; t[u]++, t[v]++;
        ans = ans*t[u]%mod*t[v]%mod;
    }
    cout << ans << '\n';
    return 0;
}