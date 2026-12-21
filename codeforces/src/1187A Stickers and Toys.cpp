//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int T, n, s, t;
int main() {
    fast;
    cin >> T;
    while (T--) {
        cin >> n >> s >> t;
        int a = s + t - n, b = s - a, c = t - a;
        cout << max(b,c)+1 << '\n';
    }
    return 0;
}