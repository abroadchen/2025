//
// Created by Psy.C on 2026/12/8.
//

/**
真正学会的起点..
对每个 a[i]，累加 a[i] * (n - a[i] + 1)。
这统计"含某个位置的子区间个数 × 该位置值"类的贡献。a[i] 是所有子区间中该位置作为最小值（或最大值）时贡献的次数相关
res = Σ a[i]·(n-a[i]+1)  −  Σ min(a[i],a[i+1])·(n - max(a[i],a[i+1]) + 1)
这其实是个容斥计数：a[i]·(n-a[i]+1) 可理解为"以位置 i 为中心、被 a[i] 分隔的区间数"，但相邻会重复计数，所以减去相邻重叠项
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); i++)
#define ll long long
using namespace std;

constexpr int N = 1e5+10;
int n;
ll a[N], res;
int main() {
    fast;
    cin >> n;
    rep(i,n) {
        cin >> a[i];
        res += a[i]*(n-a[i]+1);
    }
    rep(i,n-1) {
        ll x = a[i], y = a[i+1];
        res -= min(x,y)*(n-max(x,y)+1);
    }
    cout << res << '\n';
    return 0;
}