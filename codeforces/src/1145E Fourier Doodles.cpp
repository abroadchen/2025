//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
对每个 i：
min(i,25)：当 i ≤ 25 时等于 i，当 i ≥ 26 时等于 25。
m = min(i,25)+i。
d = 2 + i%3（取值规律按 i%3 为 0→2、1→3、2→4 循环）。
输出 1 当 m % d > 0，否则输出 0
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;


int main() {
    fast;
    for (int i = 21; i <= 50; ++i)
        cout << ((min(i,25)+i)%(2+i%3) > 0 ? 1 : 0) << '\n';
    return 0;
}