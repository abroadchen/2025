//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;


signed main() {
    fast;
    int r; cin >> r;
    if (r%2) {
        if (r == 1 || r == 3) cout << "NO";
        else cout << "1 " << (r-3)/2;
    } else cout << "NO";
    return 0;
}