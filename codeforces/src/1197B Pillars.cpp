//
// Created by Psy.C on 2026/12/25.
//

/**
真正学会的起点..
mx 存数组最大值，t 存它的下标（并列取最后者）。
从最大值左右同时向外扩张，指针 l=r-1 向左、r=t+1 向右。
每次取两端中较大的那一个（贪心），同时要求：取出的数必须严格小于当前已取的最大值 now（即构建严格递减序列，因为是从最大值开始往外拿，越往外越小）。
一旦发现两端中较大的那个 ≥ now → 序列不再严格递减 → 输出 NO。
全部取完且无冲突 → YES。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5+5;
int a[N];
int main() {
    fast;
    int n, i = 1, mx = -1, t = 0;
    cin >> n;
    while (i <= n) {
        cin >> a[i];
        if (mx < a[i]) { mx = a[i]; t = i; }
        i++;
    }
    int l = t-1, r = t+1, now = mx;
    while (l >= 1 || r <= n) {
        if (l < 1) {//左端已出界
            if (a[r] >= now) { cout << "NO\n"; return 0; }
            now = a[r]; r++;
        } else if (r > n) {//右端已出界
            if (a[l] >= now) { cout << "NO\n"; return 0; }
            now = a[l]; l--;
        } else {//两端都在
            bool f = 0;
            if (a[l] > a[r]) f = 1;//左端更大，优先取左端
            if (max(a[l],a[r]) >= now) { cout << "NO\n"; return 0; }
            if (f) { now = a[l]; l--; } else { now = a[r]; r++; }
        }
    }
    cout << "YES\n";
    return 0;
}