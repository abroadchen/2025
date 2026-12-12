//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
把 s 转成 1 索引(前面补个空格),便于从 n 往下遍历
p 维护一个关键值:从当前位置 i 出发,找到的满足"等距三重相同字符"的【最靠左】的结束位置。
外层循环 i 从 n 倒序到 1:
对每个起点 i,在内层用 j = 1,2,3,... 枚举步长:
检查 s[i], s[i+j], s[i+2*j] 三个位置字符是否完全相同。
一旦找到第一个满足条件的 j,记下结束位置 i+2*j,更新 p = min(p, i+2*j),并 break(这个起点只要找到一组就够,不必继续)。
然后累加 ans += n - p + 1。
n - p + 1 表示"从当前位置 i 能在至少到 p 这段右端范围形成多少个有效子串"
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

int n;
string s;
ll ans;
int main() {
    fast;
    cin >> s; n = s.size(); s = ' ' + s;
    int p = n+1;
    for (int i = n; i; i--) {
        for (int j = 1; i+2*j <= n; j++)
            if (s[i] == s[i+j] && s[i+j] == s[i+2*j]) {
                p = min(p,i+2*j);
                break;
            }
        ans += n-p+1;
    }
    cout << ans;
    return 0;
}