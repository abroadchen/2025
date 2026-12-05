//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
n：数组长度（值的范围，似乎值域为 1..n）。
k：操作次数/出现的次数。
f[i]：值 i 第一次出现的位置。
l[i]：值 i 最后一次出现的位置。
ans：最终答案
f[i] 先初始化为 k+1（一个"无穷大"哨兵，表示还没出现过）。
读入 k 个操作，每个操作给出 x。
若 f[x] == k+1：说明 x 第一次出现，记录 f[x] = i（当前是第 i 个位置）。
每次读到 x 都更新 l[x] = i（最后出现位置）
若某个值 i 从未出现过（f[i] == k+1），ans++
对值 i, i+1：
条件1 l[i+1] < f[i]：值 i+1 最后一次出现的位置 早于 值 i 第一次出现的位置。这表示在操作序列中，i+1 的"全程"都在 i 的"全程"之前，二者没有交叉，可以相邻放置（i+1 在前、i 在后）。
条件2 l[i] < f[i+1]：值 i 最后一次出现位置早于值 i+1 首次出现位置，表示二者无交叉，可相邻放置（i 在前、i+1 在后）。
每个满足的条件就 ans++。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1; i<=n; i++)
#define ll long long
using namespace std;

constexpr int N = 1e5+5;
int n, k, f[N], l[N];
ll ans;
int main() {
    fast;
    cin >> n >> k;
    rep(i,n) f[i] = k + 1;
    rep(i,k) {
        int x; cin >> x;
        if (f[x] == k+1) f[x] = i;
        l[x] = i;
    }
    rep(i,n) if (f[i] == k+1) ans++;
    rep(i,n-1) {
        if (l[i+1] < f[i]) ans++;
        if (l[i] < f[i+1]) ans++;
    }
    cout << ans << '\n';
    return 0;
}