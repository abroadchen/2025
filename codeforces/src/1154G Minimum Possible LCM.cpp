//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
cnt[a]：值 a 出现的次数。
v[a]：值为 a 的所有下标列表。
res 记录最小 LCM，a、b 记录对应下标。
注意 a 变量被复用为读入值和最终下标，稍后覆盖
对每个 d，遍历它的倍数 i。
若值 i 出现次数 ≥2：说明存在两数相等，k1=k2=i，直接作为最小两个，break。
若值 i 出现 1 次：加入候选，找最小的两个不同 d 的倍数。
本质：在 d 的倍数序列里，贪心地取最小的两个出现的数 k1≤k2，这两个数的 gcd 至少为 d，其 lcm 的最小可能为 k1*k2/d。
若找到两个数（k2≠-1），计算 lcm = k1*k2/d。
若比当前最小更小，更新 res，并记录下标：取 k1 的第一个下标、k2 的最后一个下标。
v[k2].back() 取最后一个下标（当 k1==k2 是同一值时，用第一个和最后一个保证 i<j）
保证下标升序输出
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; ++i)
#define ll long long
using namespace std;

constexpr ll N = 1e7, inf = 1e15;

int n, cnt[N+10];
vector<int> v[N+10];
int main() {
    fast;
    cin >> n;
    ll res = inf, a, b = 0;
    rep(i,n) { cin >> a; cnt[a]++; v[a].push_back(i); }
    rep(d,N) {
        int k1 = -1, k2 = -1;
        for (int i = d; i <= N; i += d) {
            if (cnt[i] >= 2) {
                if (k1 == -1) k1 = k2 = i; else k2 = i;
                break;
            }
            if (cnt[i] == 1) {
                if (k1 == -1) k1 = i;
                else { k2 = i; break; }
            }
        }
        if (~k2) {
            ll p = 1ll*k1*k2/d;
            if (p < res) {
                res = p;
                a = v[k1][0]; b = v[k2].back();
            }
        }
    }
    if (a > b) swap(a, b);
    cout << a << ' ' << b;
    return 0;
}