//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
读入 n-1 条边，统计每个结点的度数 deg[]。
检查是否存在度数为 2 的结点；只要有一个，就 NO；全没有则 YES。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5+10;
int n, deg[N];
int main() {
    fast;
    cin >> n;
    for (int i = 0, x, y; i < n-1; ++i) { cin >> x >> y; ++deg[x], ++deg[y]; }
    bool f = 1;
    for (int i = 1; i <= n; ++i)
        if (deg[i] == 2) { f = 0; break; }
    if (f) cout << "YES\n"; else cout << "NO\n";
    return 0;
}