//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
using namespace std;

int n, m;
int main() {
    fast;
    cin >> n >> m;
    rep(i,n/2) rep(j,m) cout << i << ' ' << j << '\n' << n-i+1 << ' ' << m-j+1 << '\n';
    if (n%2 == 1) {
        int x = n/2+1;
        rep(i,m/2) cout << x << ' ' << i << '\n' << x << ' ' << m-i+1 << '\n';
        if (m%2 == 1) cout << x << ' ' << m/2+1 << '\n';
    }
    return 0;
}