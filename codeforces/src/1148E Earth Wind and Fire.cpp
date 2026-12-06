//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
p：值。
u：原始下标（原始编号）。
按 p 升序重载 <，用于排序
读入 a、b 两个序列，并把各自下标存进 .u，然后分别按值升序排序
d[i] = b[i] - a[i]：第 i 个（排序后的）位置，a 需要增加多少才能变成 b。
前缀和 sum += d[i]：
若某时刻 sum < 0 → 无解，输出 NO。
最终 sum != 0 → 总和不为 0，说明总量不等 → 无解，输出 NO
扫描每个位置：
d[i] > 0：该位置富余，把下标压入栈 st。
d[i] < 0：该位置亏缺，需要从前面富余的栈中取"水"补给。每次取能转移的 dis = min(富余, 亏缺)，记录一次转移操作 (富余方原下标, 亏缺方原下标, 转移量)，更新双方差值，富余方耗尽出栈、亏缺方补满就跳出
输出转移操作总数 v1.size()。
每行：富余方原下标、亏缺方原下标、转移量
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define int long long
using namespace std;

constexpr int N = 3e5+5;
struct node {
    int p, u;
    bool operator<(const node &o) const { return p < o.p; }
} a[N], b[N];

int d[N], sum, st[N], tp;
vector<int> v1, v2, v3;
signed main() {
    fast;
    int n; cin >> n;
    rep(i,n) cin >> a[i].p, a[i].u = i;
    rep(i,n) cin >> b[i].p, b[i].u = i;
    sort(a+1,a+1+n); sort(b+1,b+1+n);
    rep(i,n) d[i] = b[i].p - a[i].p;
    rep(i,n) {
        sum += d[i];
        if (sum < 0) return cout << "NO\n", 0;
    }
    if (sum != 0) return cout << "NO\n", 0;
    cout << "YES\n";
    rep(i,n) {
        if (d[i] > 0) st[++tp] = i;
        else if (d[i] < 0) {
            while (tp) {
                int dis = min(d[st[tp]], -d[i]);
                v1.push_back(a[st[tp]].u), v2.push_back(a[i].u);
                v3.push_back(dis);
                d[st[tp]] -= dis, d[i] += dis;
                if (d[st[tp]] == 0) tp--;
                if (d[i] == 0) break;
            }
        }
    }
    cout << v1.size() << '\n';
    for (int i = 0; i < v1.size(); i++)
        cout << v1[i] << ' ' << v2[i] << ' ' << v3[i] << '\n';
    return 0;
}