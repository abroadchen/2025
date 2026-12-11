//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
读 n。
循环 n 次，每次读一个字符串 str，取首字母 str[0] 作为 key 在 mp 中计数 +1。
结果：mp 里存的是每个首字母出现的次数。
对每个出现次数 val：
a = val/2，b = val - a → 即把 val 拆成 a + b，其中 a = floor(val/2)。
ans += C(a,2) = a*(a-1)/2
ans += C(b,2) = b*(b-1)/2
最后输出 ans
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 1005;
int n;
char str[N];
map<char,int> mp;
ll ans;
int main() {
    fast;
    cin >> n;
    while (n--) { cin >> str; mp[str[0]]++; }
    for (auto val : mp | views::values) {
        int a = val/2, b = val-a;
        ans += a*(a-1)/2;
        ans += b*(b-1)/2;
    }
    cout << ans << '\n';
    return 0;
}