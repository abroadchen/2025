//
// Created by Psy.C on 2026/12/25.
//

/**
真正学会的起点..
b[1..n-1] 存放相邻两点间距（共 n-1 个间隔）
a[n]-a[1] 是从最左点到最右点的总长度
降序排序所有相邻间隔，把最大的 k-1 个从总长度里剪掉。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
using namespace std;

constexpr int N = 5e5;
int cmp(int x, int y) { return x > y; }
int n, k, a[N], b[N], sum;
int main() {
    fast;
    cin >> n >> k;
    rep(i,n) {
        cin >> a[i];
        if (i >= 2) b[i-1] = a[i] - a[i-1];
    }
    sum = a[n] - a[1];
    sort(b+1,b+n,cmp);
    rep(i,k-1) sum -= b[i];
    cout << sum << '\n';
    return 0;
}