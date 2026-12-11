//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
(a)	mx == 1	所有值都只出现 1 次（全互异），天然整齐
(b)	b[mx]*mx == i-1	出现 mx 次的值有 b[mx] 个，共 b[mx]*mx 个元素 = i-1，即差 1 个元素可满（删掉那个频次不同的数）
(c)	(mx-1)*b[mx-1] == i-mx	出现 mx-1 次的值 b[mx-1] 个，共覆盖 i-mx 个元素，剩下 mx 个元素由那个 mx 频次的值占用（删它一次降为 mx-1）
只要任一成立，ans = i

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
using namespace std;

constexpr int N = 1e5+5, inf = 2e9;
int n, a[N], b[N], cnt[N];
int main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i];
    int mx = -inf, ans = -1;
    rep(i,n) {
        b[cnt[a[i]]]--; cnt[a[i]]++; b[cnt[a[i]]]++;
        mx = max(mx, cnt[a[i]]);
        if (mx == 1) ans = i;
        else if (b[mx]*mx == i-1) ans = i;
        else if ((mx-1)*b[mx-1] == i-mx) ans = i;
    }
    cout << ans;
    return 0;
}