//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
r1[x] = 值为 x 的那个元素在 r 中的位置(即 r 的位置逆);
c1[x] = 值为 x 的元素在 c 中的位置(位置逆);
r1[r[i]]、c1[c[i]] 维护位置↔值的双向映射。
目标是让 r[i]=i 且 c[i]=i
对每个 i 从 1 到 n,想办法让 第 i 行、第 i 列就位:

p = r1[i] = "值 i 在 r 中所处的位置";
q = c1[i] = "值 i 在 c 中所处的位置";
若 p==i 且 q==i,说明第 i 行第 i 列已经正确,跳过。
否则做一次操作,交换:

r 中:把位置 p 和 i 处的值交换 → 让值 i 到位置 i(即 r[i]=i 就位);
c 中:把位置 q 和 i 处的值交换 → 让值 i 到位置 i(即 c[i]=i 就位);
对应的两个交换的四个维度就是输出 (p, i, i, q)——行交换 (p,i),列交换 (i,q)。同时维护四张逆表。


光交换值和 c 里的值还不够,因为 r1、c1 这两张"位置表"记录的是旧位置,交换后它们就过期了,必须同步更新
r1[r[i]]:值 r[i] 现在所处的位置(应该是 i);
r1[r[p]]:值 r[p] 现在所处的位置(应该是 p);
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; ++i)
using namespace std;

constexpr int N = 1005;
int n, r[N], r1[N], c[N], c1[N], cnt, ans[N][4];
int main() {
    fast;
    cin >> n;
    rep(i,n) cin >> r[i], r1[r[i]] = i;
    rep(i,n) cin >> c[i], c1[c[i]] = i;
    rep(i,n) {
        int p = r1[i], q = c1[i];
        if (p == i && q == i) continue;
        cnt++;
        ans[cnt][0] = p, ans[cnt][1] = i, ans[cnt][2] = i, ans[cnt][3] = q;
        swap(r1[r[i]],r1[r[p]]); swap(c1[c[i]],c1[c[q]]);
        swap(r[i],r[p]); swap(c[i],c[q]);
    }
    cout << cnt << '\n';
    rep(i,cnt) cout << ans[i][0] << ' ' << ans[i][1] << ' ' << ans[i][2] << ' ' << ans[i][3] << '\n';
    return 0;
}