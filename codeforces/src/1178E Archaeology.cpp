//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
在 s 前加哨兵 -，让下标从 1 开始方便。
l 从最左、r 从最右开始。
比较窗口内最外两端 s[l], s[l+1] 与 s[r-1], s[r] 四个字符。
逐个尝试配对，只要左端两个里有任一个等于右端两个里的任一个，就取一个共同字符存入 ans（作为左半部分）。
因为窗口是 4 个字符，一定能找到一对相同字符（抽屉原理），保证了对称性。
每轮 l+=2, r-=2（两端各向内移 2）
若中间剩余 ≥2 个字符（说明整体构造已达到 "两倍顶点附近"），则把正中间那个字符取来当回文中心
最终输出：ans[1..cnt]（正序）→ 中心 → ans[cnt..1]（逆序），正好构成一个回文。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 1e6+5;
string s;
char ans[N];
ll cnt;
int main() {
    fast;
    cin >> s; s = '~' + s;
    ll l = 1, r = s.size()-1;
    while (l+1 < r-1) {
        if (s[l] == s[r]) ans[++cnt] = s[l];
        else if (s[l] == s[r-1]) ans[++cnt] = s[r-1];
        else if (s[l+1] == s[r]) ans[++cnt] = s[l+1];
        else ans[++cnt] = s[l+1];
        l += 2, r -= 2;
    }
    for (int i = 1; i <= cnt; i++) cout << ans[i];
    if (r-l+1 >= 2) cout << s[(s.size()-1)/2+1];
    for (int i = cnt; i >= 1; i--) cout << ans[i];
    return 0;
}