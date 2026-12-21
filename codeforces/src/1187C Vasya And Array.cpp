//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
用 b[j] 记录位置 j 是否是一个下降断点（a[j] > a[j+1]）：

b[j] = 0：未知/默认。
b[j] = 1：位置 j 处必须是 a[j] ≤ a[j+1]（非下降）。
b[j] = -1：位置 j 处必须是 a[j] > a[j+1]（下降）
先处理所有 t=1：把它们区间内的所有断点标记为 b[j]=1（强制非下降）。因为非下降的约束最严格、优先级高，先确立下来。
再处理 t=0：在区间 [l,r] 内找第一个还没被标记为 b[j]=1 的位置，把它设为 b[j]=-1（这里作为下降点）。若整个区间所有断点都已被 b[j]=1 标记了（即没有任何可下降的位置），则无解，输出 NO。
注意代码只标记一个 -1 就 break，因为只要区间内存在一个下降位置就满足 t=0 了
ans 初始 1（a[1]=1+inf）。
每到一个位置 i，如果 b[i]=1（非下降点），ans 加 1，a[i+1]=ans+inf 就 > a[i]，满足 a[i]≤a[i+1]。
如果 b[i]=-1（下降点），ans 减 1，a[i+1] < a[i]，满足 a[i]>a[i+1]。
如果 b[i]=0（未标记），ans 不变，a[i+1]=a[i]（等于，也算 ≤）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
using namespace std;

constexpr int N = 1010, inf = 1e5;
struct node {
    int t, l, r;
    bool operator<(const node& o) const { return t > o.t; }
} a[N];
int n, m, b[N];
int main() {
    fast;
    cin >> n >> m;
    rep(i,m) cin >> a[i].t >> a[i].l >> a[i].r;
    sort(a+1,a+m+1);
    rep(i,m) {
        if (a[i].t == 1) {
            for (int j = a[i].l+1; j <= a[i].r; ++j) b[j] = 1;
        } else {
            bool f = 1;
            for (int j = a[i].l+1; j <= a[i].r; ++j)
                if (b[j] != 1) { b[j] = -1; f = 0; break; }
            if (f) { cout << "NO\n"; return 0; }
        }
    }
    cout << "YES\n";
    int ans = 1;
    rep(i,n) ans += b[i], cout << ans+inf << ' ';
    return 0;
}