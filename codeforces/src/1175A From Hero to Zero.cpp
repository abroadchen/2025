//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
先把 n%k 个"−1"操作一次性批量计入,把 n 变成最近的 k 的倍数
一次除法,把 n 除以 k。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

int T;
ll n, k, ans;
int main() {
    fast;
    cin >> T;
    while(T--) {
        cin >> n >> k; ans = 0;
        while (n) {
            if (n%k) ans += n%k, n = n/k*k;
            else { ans++; n /= k; }
        }
        cout << ans << '\n';
    }
    return 0;
}