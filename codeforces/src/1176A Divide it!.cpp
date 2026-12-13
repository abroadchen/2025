//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
给一个数 n，每次只能执行三种操作之一：
若 n 是偶数：n = n/2
若 n 能被 3 整除：n = 2n/3
若 n 能被 5 整除：n = 4n/5
问最少几步能把 n 变成 1；若无法做到输出 -1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

int q;
int main() {
    fast;
    cin >> q;
    while (q--) {
        ll n; cin >> n;
        int ans = 0;
        while (1) {
            if (n == 1) { cout << ans << '\n'; break; }
            ans++;
            if (n%2 == 0) n>>=1;
            else if (n%3 == 0) n = (2*n)/3;
            else if (n%5 == 0) n = (4*n)/5;
            else { cout << "-1\n"; break; }
        }
    }
    return 0;
}