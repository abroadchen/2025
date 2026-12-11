//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
n：字符串长度。
s：原字符串
条件 i != n-1 && now%2 == 0（不是最后一个字符，且计数器 now 为偶数）：
看 s[i] 和 s[i+1]。
若不相同：把 s[i] 加入 str，now++（说明这一位被保留）。
若相同：什么都不做，now 不变（相当于跳过了 s[i]）。
否则（即 i == n-1 或 now%2 == 1）：
无条件把 s[i] 加入 str，now++。
if (now%2 == 1) now--：如果 now 是奇数，就减 1（使其变为偶数）。
输出 n-now：删除的字符个数。
输出 str 的前 now 个字符。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<n; i++)
using namespace std;

int n, now;
string s, str;
int main() {
    fast;
    cin >> n >> s;
    rep(i,n) {
        if (i != n-1 && now%2 == 0) {
            if (s[i] != s[i+1]) { str += s[i]; now++; }
        } else { str += s[i]; now++; }
    }
    if (now%2 == 1) now--;
    cout << n-now << '\n';
    rep(i,now) cout << str[i];
    cout << '\n';
    return 0;
}