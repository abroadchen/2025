//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
把 x 的十进制每一位重复两遍，拼成一个 2·cnt 位的新数字，再对 mod=998244353 取模。
t%10 依次得到 3,2,1，各自连续存两遍 → 数组 a 存为 [3,3,2,2,1,1]。
从高位（索引 2*cnt-1=5，即存的"1,1"）往低位拼：112233（每个数字出现两次）。
所以 calc(123) = 112233 mod 998244353
读 n 个数。
对每个数 x，取 calc(x)（展开后的模值），乘以 n，累加进 res，全程对 mod 取模。
输出 res
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int mod = 998244353;

ll a[25];
ll calc(ll x) {
    ll res = 0, cnt = 0, t = x, tot = 0;
    while (t) { cnt++; t /= 10; }
    t = x;
    for (int i = 0; i < cnt; i++) {
        a[tot++] = t%10; a[tot++] = t%10;
        t /= 10;
    }
    for (int i = 2*cnt-1; i >= 0; i--)
        res = (res*10+a[i])%mod;
    return res;
}

ll res;
int main() {
    fast;
    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        ll x; cin >> x;
        res = (res+calc(x)*n%mod)%mod;
    }
    cout << res << '\n';
    return 0;
}