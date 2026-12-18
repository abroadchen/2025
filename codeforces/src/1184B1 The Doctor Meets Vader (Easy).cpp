//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
定义二元组 (d, g)，按 d 升序排序；d 相同再按 g 升序
sort 把 b 按 d 升序排好。
b[i].g += b[i-1].g：做前缀和，使 b[i].g 变成"所有 d≤排序后第 i 个键的值 g 的总和"。（因为按 d 升序，所以前缀和 = 所有不大于当前 d 的 g 之和。）
这样每个 b[i].g 表示"键不超过 b[i].d 时累积的值"。
对每个查询 a[i]：
在 [1,m] 内二分，找最大的 d ≤ a[i] 的下标 mid；
若 b[mid].d ≤ a[i]，记录答案 ans = b[mid].g（因为前缀和，即所有 ≤a[i] 键的累积值），并向右继续找更大者（l = mid+1）；
否则 r = mid-1 向左搜。
最终 ans 即所求，输出。
由于 b 已按 d 升序，二分正确；ans 初始 0，找不到时输出 0
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define int long long
using namespace std;

constexpr int N = 1e5+5;
struct node { int d, g; } b[N];
bool cmp(node i, node j) { return i.d < j.d || (i.d == j.d && i.g < j.g); }
int n, m, a[N];
signed main() {
    fast;
    cin >> n >> m;
    rep(i,n) cin >> a[i];
    rep(i,m) cin >> b[i].d >> b[i].g;
    sort(b+1,b+1+m,cmp);
    rep(i,m) b[i].g += b[i-1].g;
    rep(i,n) {
        int l = 1, r = m, mid, ans = 0;
        while (l <= r) {
            mid = (l+r)>>1;
            if (b[mid].d <= a[i]) { ans = b[mid].g; l = mid+1; }
            else r = mid-1;
        }
        cout << ans << '\n';
    }
    return 0;
}