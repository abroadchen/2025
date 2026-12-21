//
// Created by Psy.C on 2026/12/20.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n, m, k;
int main() {
    fast;
    cin >> n >> m >> k;
    if (m >= n && k >= n) cout << "YES"; else cout << "NO"; 
    return 0;
}