//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 1e5+5;
ll n, a[N], m, l, r;
int main() {
    fast;
    cin >> n;
    for (int i = 1, x; i <= n; i++) { cin >> x; a[i] = x + a[i-1]; }
    cin >> m;
    while (m--) {
        cin >> l >> r;
        cout << (a[r]-a[l-1])/10 << '\n';
    }
    return 0;
}