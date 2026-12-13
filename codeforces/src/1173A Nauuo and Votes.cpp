//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
输出 -: 队伍1(b、即 y 方)必胜 → x+z < y
输出 +: 队伍1必胜 → x > y+z
输出 0: 必定平局 → x==y 且 z==0
输出 ?: 结果不确定 → 其余情况
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int x, y, z;
int main() {
    fast;
    cin >> x >> y >> z;
    if (x + z < y) cout << "-\n";
    else if (x > y + z) cout << "+\n";
    else if (x == y && z == 0) cout << "0\n";
    else cout << "?\n";
    return 0;
}