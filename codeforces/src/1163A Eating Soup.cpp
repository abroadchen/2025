//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n, m;
int main() {
    fast;
    cin >> n >> m;
    if (m == 0) cout << 1 << '\n';
    else cout << min(m,n-m) << '\n';
    return 0;
}