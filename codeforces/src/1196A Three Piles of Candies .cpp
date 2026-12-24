//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

int q;
ll a, b, c;
int main() {
    fast;
    cin >> q;
    while(q--) {
        cin >> a >> b >> c;
        cout << ((a+b+c)>>1) << '\n';
    }
    return 0;
}