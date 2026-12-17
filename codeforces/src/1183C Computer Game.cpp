//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
假设"贵的操作"用 x次，累计消耗 a*x。
剩余预算 k-ax（要求严格 < k，所以 a*x >= k 直接判定不可行）。
剩下的 n-x 天用便宜的（花费b ），剩余预算够用次数最多为 (k-a*x)/b。
- ((k-a*x)%b == 0) 是个小技巧：因为要求严格小于 k（不能刚好用完使累计等于k ），所以当余数恰为 0（能整除）时，实际可用的便宜次数要减 1。
若 便宜的可用次数 ≥ 需要的 n-x 次，即 x + 便宜可用次数 ≥ n，则该 x 可行，返回 true。
本质就是判断：用 x次贵的 + 尽量多便宜的，能否撑满 n天且全程严格不超预算
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;
int a, b, k, n;
bool check(int x) {
    if (a*x >= k) return 0;
    return x+(k-a*x)/b-((k-a*x)%b == 0) >= n;
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

signed main() {
    fast;
    int q = rd();
    while (q--) {
        k = rd(), n = rd(), a = rd(), b = rd();
        if (min(a,b)*n >= k) { cout << "-1\n"; continue; }
        int l = 0, r = n, mid, ans = 0;
        while (l <= r) {
            mid = (l+r)>>1;
            if (check(mid)) l = mid+1, ans = mid;
            else r = mid-1;
        }
        cout << ans << '\n';
    }
    return 0;
}