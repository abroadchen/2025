//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
w = 列数（向右要走的步数），h = 行数（向下要走的步数）
每个"步"有两种选择（要么向右要么向下），总共走 w+h 步，于是每一步 2 种可能 → 2^(w+h)
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int mod = 998244353;
ll w, h, ans = 1;
int main() {
    fast;
    cin >> w >> h;
    for (int i = 1; i <= w+h; i++) { ans <<= 1; ans %= mod; }
    cout << ans;
    return 0;
}