//
// Created by Psy.C on 2026/12/15.
//

/**
真正学会的起点..
商部分 x/z + y/z 是当前满组数；余数部分 x%z 和 y%z 决定还能不能多凑一组。
若 (x%z) + (y%z) >= z，则余数合起来还可再凑一组 → 能 +1。
分支 1：某瓶余数为 0
如果有一瓶的余数已经是 0，那么无法通过搬移增加满组数（搬只会破坏整数个，或把已满的拆开），满组数就是当前的 x/z + y/z，搬移数 0。
分支 2：两瓶余数之和还差一点
k = z - y%z 是把 y 的余数补满到 z 所需的个数。
如果 x%z < k：x 的余数不够补 → 搬了也补不满，多不出组 → 满组数不变，搬移 0。
否则（x%z >= k）：拿 k 个给 y，y 的余数凑成整 z（多 1 组），x 的余数减掉 k。
当 x%z >= k 时，我们从 x 拿 k 个给 y：
y 的余数 y%z + k = z → 正好补满，y 多出 1 个整组；
x 的余数 x%z - k ≥ 0，仍非负，不会减少 x 的整组数。
于是满组数 = (x/z + 1 组) + y/z，比原来多了 1；代价就是搬移了 k 个。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

ll x, y, z;
int main() {
    fast;
    cin >> x >> y >> z;
    if (x%z > y%z) swap(x, y);
    if (x%z == 0ll || y%z == 0ll) cout << x/z+y/z << ' ' << 0;
    else {
        ll k = z-y%z;
        if (x%z < k) cout << x/z+y/z << ' ' << 0;
        else {
            x -= k; y += k;
            cout << x/z+y/z << ' ' << k;
        }
    }
    return 0;
}