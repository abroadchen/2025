//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
n % 4	输出	含义
0	1 A	先手胜，步数 1
1	0 A	先手胜，步数 0
2	1 B	后手胜，步数 1
3	2 A	先手胜，步数 2
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;


int main() {
    fast;
    ll n; cin >> n;
    if (n%4 == 0) cout << 1 << ' ' << 'A' << '\n';
    else if (n%4 == 1) cout << 0 << ' ' << 'A' << '\n';
    else if (n%4 == 2) cout << 1 << ' ' << 'B' << '\n';
    else if (n%4 == 3) cout << 2 << ' ' << 'A' << '\n';
    return 0;
}