//
// Created by Psy.C on 2026/12/8.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

ll a, b;
int main() {
    fast;
    cin >> a >> b;
    ll t = abs(a-b), mn = 1ll<<62, p = 0;
    for (int i = 1; i*i <= t; i++) if (t%i == 0) {
        ll k1 = (i-a%i)%i, k2 = (t/i-a%(t/i))%(t/i);
        ll a1 = (a+k1)/__gcd(a+k1,b+k1)*(b+k1);
        ll a2 = (a+k2)/__gcd(a+k2,b+k2)*(b+k2);
        if (mn > a1) { mn = a1; p = k1; }
        if (mn > a2) { mn = a2; p = k2; }
    }
    cout << p;
    return 0;
}