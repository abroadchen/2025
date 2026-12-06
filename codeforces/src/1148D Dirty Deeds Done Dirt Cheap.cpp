//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
有 n 对输入 (a[i], b[i])。
对每一对，如果 a[i] > b[i] 归入 c 类，否则归入 d 类。
两类里选"个数更多"的一类，按某种排序输出对应下标
遍历每对：a[i] > b[i] 时，c 类计数 x++，并把 (a[i], i) 存入 c（以 a 值记录）。
否则，d 类计数 y++，把 (b[i], i) 存入 d（以 b 值记录）。
z = c.size() 后面用于输出时定位
若 x >= y（c 类更多），输出 x，把 c 按值升序排，按下标+1 输出位置。
否则（d 类更多），输出 y，把 d 升序排序，但要从末尾向前逆序输出（for (i = n-z-1; i >= 0; i--)，
注意 n-z-1 = d.size()-1，即从 d 的最后一项往回打印）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ii pair<int, int>
using namespace std;

int x, y, z;
int main() {
    fast;
    int n; cin >> n;
    vector<int> a(n), b(n);
    vector<ii> c, d;
    for (int i = 0; i < n; i++) {
        cin >> a[i] >> b[i];
        if (a[i] > b[i]) { x++; c.emplace_back(a[i],i); }
        else { y++; d.emplace_back(b[i],i); }
    }
    z = c.size();
    if (x >= y) {
        cout << x << '\n';
        ranges::sort(c);
        for (int i = 0; i < z; i++) cout << c[i].second+1 << ' ';
    } else {
        cout << y << '\n';
        ranges::sort(d);
        for (int i = n-z-1; i >= 0; i--) cout << d[i].second+1 << ' ';
    }
    return 0;
}