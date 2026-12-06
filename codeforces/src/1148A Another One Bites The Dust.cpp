//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
先把 c * 2 加入答案（c 被"完整利用"两次）。
再把 mn * 2 加入答案（a、b 中较小的那个也"成对"地利用两次）。
然后从 a、b 各自减去 mn，使较小者变为 0
如果 a 或 b 还有剩余（即两者不相等，多余了一个），则答案再加 1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

ll a, b, c, ans;
int main() {
    fast;
    cin >> a >> b >> c;
    ll mn = min(a, b);
    ans += c*2; ans += mn*2;
    a -= mn; b -= mn;
    if (a || b) ans++;
    cout << ans << '\n';
    return 0;
}