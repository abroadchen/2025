//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
读入 n、模数 p、系数 k。
对每个数 x，计算 t = (x⁴ − k·x) mod p（注意括号内是 (x²·x·x − k·x)，即 x⁴ − k·x）。
mp[t] 记录"值为 t 已经出现过多少次"。
对每个新数，如果已有 mp[t] 个相同 t 的旧数，就把它跟这 mp[t] 个各组成一对，累加 res += mp[t]；然后更新计数 ++mp[t]
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
map<ll,ll> mp;
int main() {
    fast;
    ll n = rd(), p = rd(), k = rd(), res = 0;
    for (int i = 1; i <= n; ++i) {
        ll x = rd(), t = ((((((x*x)%p*x)%p*x)%p-k*x)%p)%p+p)%p;
        if (mp.count(t) == 1) res += mp[t];
        ++mp[t];
    }
    cout << res << '\n';
    return 0;
}