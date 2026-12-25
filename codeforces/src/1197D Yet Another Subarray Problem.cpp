//
// Created by Psy.C on 2026/12/25.
//

/**
真正学会的起点..
(j-i+m)/m：当 j-i < m 时，(len+m)/m = 1（因 len ≤ m-1）。所以收固定 1 次费 k。
既然最多只收一次 k，直接 O(n²) 枚举所有子区间，取区间和减 k 的最大值。
n < m 时：任意区间长度 < m，最多收一次费 k，O(n²) 枚举即可。
x[i] = 从 i 开头的长度 ≤ m 的区间中，最大的前缀和 s[j]（j ∈ [i, i+m-1]）。
意义：以 i 为左端点时，能得到的最好"右段贡献" = 这个窗口内最大的 s[j]
因为每 m 个元素收一次费 k，所以每个起点 i 对应的最优区间会受"跨过多少个整 m 批"影响。
按 j ≡ i (mod m) 分组处理，mx 维护到当前位置为止的 max(x[j]) 再逐批扣 k，再用 mx - s[j-1] 更新答案。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (ll i = j; i <= k; i++)
#define ll long long
using namespace std;

constexpr int N = 3e5+5;
ll n, m, k, a[N], s[N], ans, x[N], mx;
int main() {
    fast;
    cin >> n >> m >> k;
    rep(i,1,n) cin >> a[i], s[i] = s[i-1] + a[i];
    if (n < m) {
        rep(i,1,n) rep(j,i,n) ans = max(ans,s[j]-s[i-1]-k*((j-i+m)/m));
        cout << ans << '\n';
        return 0;
    }
    memset(x,0xcf,sizeof(x));
    rep(i,1,n) for (ll j = i; j <= i+m-1 && j <= n; j++)
        x[i] = max(x[i],s[j]);
    rep(i,0,m-1) {
        mx = x[0];
        ll j = n;
        while (j%m != i) j--;// 找第一个 ≤n 且 j≡i (mod m) 的位置
        for (; j >= 1; j -= m) {
            //汇总当前位置的最优右段
            mx = max(mx,x[j]); mx -= k;//每跨一个完整批次(m)扣一次搬运费
            ans = max(ans, mx-s[j-1]);//用当前最优右段减去左端前缀和
        }
    }
    cout << ans << '\n';
    return 0;
}