//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
b[]:原始数组。
a[]:check 里的工作副本。
m:模数(值域上界)。
遍历每个位置 i,目标是使整个前缀非递减(a[i] ≥ a[i-1])。

a[i] == a[i-1]:本来就相等,符合条件,跳过。

a[i] < a[i-1](需要抬高 a[i]):

要从 a[i] 升到 a[i-1],需要加 a[i-1] - a[i]。
如果这个差值 > x(超过允许的最大操作次数),无解返回 0。
否则把这个差值加上,a[i] = a[i-1]。
a[i] > a[i-1](已经递增):

这里有个贪心选择:能不能把 a[i]降等效成"加满一圈"(即加 m-(a[i]-a[i-1]) 使其绕回后 ≤ a[i-1] 的下一位)?
若 m-(a[i]-a[i-1]) <= x(加一圈的步数 ≤ x,可行),则选择绕圈操作 a[i] = a[i-1],让当前位置与前一位置取齐,给后续留下更多空间(减小后面的值),这对整体非递减更有利。
若绕圈代价太大(> x),就保持 a[i] 不变(反正它已经 ≥ a[i-1],不破坏非递减)。
贪心核心:为了让后面的元素更容易满足非递减(尽量小),在可行范围内尽量把当前值压到 a[i-1] 一样小。而"压小"可以通过"加一整圈(模 m)"实现,代价是 m - (差)。
check 对 x 具有单调性:允许的操作次数越多越容易成功(若 x 可行,则 x+1 也可行)。
所以对"最小可行 x"做二分,下界 0、上界 m(最多加一圈)。
最终 l 就是最小所需的最大操作次数。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
#define ll long long
using namespace std;

constexpr int N = 3e5+10;

ll n, a[N], b[N], m;
bool check(ll x) {
    rep(i,n) a[i] = b[i];
    rep(i,n) {
        if (a[i] == a[i-1]) continue;
        if (a[i] < a[i-1]) {
            if (a[i-1] - a[i] > x) return 0;
            a[i] = a[i-1];
        } else {
            if (m-(a[i]-a[i-1]) <= x) a[i] = a[i-1];
        }
    }
    return 1;
}

int main() {
    fast;
    cin >> n >> m;
    rep(i,n) cin >> b[i];
    ll l = 0, r = m, mid;
    while (l < r) {
        mid = (l+r)>>1;
        if (check(mid)) r = mid; else l = mid+1;
    }
    cout << l << '\n';
    return 0;
}