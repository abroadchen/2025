//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
T：测试用例数。
n：这组数的个数。
a[1..n]：读入。
sort 升序排序。
x = a[1]*a[n]：最小元素 × 最大元素，作为候选原数 x。
因为如果 x 存在，它的正因子对里最小的是最小因子、最大的是最大因子，二者乘积必为 x
检查对称位置 a[i] 与 a[n-i+1] 的乘积是否都等于 x。
只要有任意一对不满足，f=1（失败标记），跳出。
含义：排序后，因子从两端向中间配对相乘，必须每一对都等于 x。若不成立说明这组数不是某个数的完整正因子对集合
从 1 到 √x 枚举，统计 x 的正因子总数 ans：
i*i == x：完全平方根，因子只算 1 个（如 4 的因子 2 只算一次）。
否则 i 是因子则 i 和 x/i 都算，+2。
ans - 2 != n：因子总数减去 1 和 x 本身这两个（最内最外两端已用于定 x），应等于给定的 n。若不相等说明数量对不上，输出 -1
所有校验通过，输出原数 x。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; i++)
#define int long long
using namespace std;

constexpr int N = 5010;
int T, n, a[N], ans;
bool f;
signed main() {
    fast;
    cin >> T;
    while (T--) {
        cin >> n; f = 0;
        rep(i,1,n) cin >> a[i];
        sort(a+1,a+n+1);
        int x = a[1]*a[n];
        rep(i,2,n/2+1) if (a[i]*a[n-i+1] != x) { f = 1; break; }
        if (f) { cout << -1 << '\n'; continue; }
        ans = 0;
        for (int i = 1; i*i <= x; i++) {
            if (i*i == x) ans++;
            else if (x%i == 0) ans += 2;
        }
        if (ans - 2 != n) { cout << -1 << '\n'; continue; }
        cout << x << '\n';
    }
    return 0;
}