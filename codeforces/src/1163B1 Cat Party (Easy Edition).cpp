//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
f[c]：值 c 出现了几次；
cnt[k]：当前有多少个"不同的值"其出现次数正好是 k。
mx：当前所有 f 的最大值。

这样当某个频次对应的"值数量 × 频次 = 覆盖的元素个数"时，就能判断是否整齐
模拟"把一个元素 c 的出现次数从 k 变为 k+1"：把 f[c] 所在频次桶 -1，再在新频次桶 +1，并更新最大频次 mx
四种可行情形（删除 ≤1 个元素后所有数出现次数相同）：

(a) cnt[1]==i：i 个数全互不相同，每种出现 1 次 → 已整齐，OK。
(b) cnt[i]==1：i 个数全是同一个值（出现 i 次）→ 已整齐，OK。
(c) cnt[1]==1 && cnt[mx]*mx == i-1：恰有 1 个数出现 1 次（删它），其余 cnt[mx] 个值都出现 mx 次且共覆盖 i-1 个元素 → 删除后整齐。
(d) cnt[mx-1]*(mx-1) == i-mx && cnt[mx]==1：恰有 1 个值出现 mx 次（删它 1 个进频率降到 mx-1），其余都出现 mx-1 次，覆盖 i-mx 个元素 → 删除后整齐。
只要任一成立，ans=i（记录当前最长可行前缀）

值 c 之前出现 f[c] 次，它属于"频次 = f[c]"这一类的成员。既然它要升到 f[c]+1 档，就得先从旧档里减掉这一员。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 1e5+10;
int n, c, cnt[N], f[N], mx, ans;
int main() {
    fast;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> c; cnt[f[c]]--; f[c]++; cnt[f[c]]++;
        mx = max(mx,f[c]);
        bool ok = 0;
        if (cnt[1] == i) ok = 1;
        else if (cnt[i] == 1) ok = 1;
        else if (cnt[1] == 1 && cnt[mx]*mx == i-1) ok = 1;
        else if (cnt[mx-1]*(mx-1) == i-mx && cnt[mx] == 1) ok = 1;
        if (ok) ans = i;
    }
    cout << ans;
    return 0;
}