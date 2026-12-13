//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
sum[i] = a[i] + a[i+1] + ... + a[n]，后缀和
对每个 i ∈ [2,n]，把 -sum[i] 插入 multiset；
multiset 默认按升序，-sum[i] 越小代表 sum[i] 越大；--s.end() 指向最大元素（最右）= 绝对值上最大的 -sum[i]？其实 --s.end() 是 multiset 的最大元素。由于插入的是 -sum[i]，最大元素对应 -sum[i] 最大即 sum[i] 最小
那这个"每次删最右（最小后缀和）以保持 k-1 个"= 保留 sum[2..n] 里最大的 k-1 个
ans -= it 因为 it 是负数（-sum），-it = sum，所以累积下来是保留的那 k-1 个最大 sum[i] 的正值之和；
再加 sum[1]（整个数组总和）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 3e5+5;
int n, k;
ll a[N], sum[N], ans;
multiset<ll> s;
int main() {
    fast;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = n; i; i--) sum[i] = sum[i+1] + a[i];
    for (int i = 2; i <= n; i++) {
        s.insert(-sum[i]);
        if (s.size() >= k) s.erase(--s.end());
    }
    for (auto it : s) ans -= it;
    cout << ans+sum[1] << '\n';
    return 0;
}