//
// Created by Psy.C on 2026/12/15.
//

/**
真正学会的起点..
0为首项，(a-1)*4为末项，a为项数。最后记得加1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int main() {
    fast;
    int x; cin >> x;
    cout << 1+(x-1)*4*x/2;
    return 0;
}