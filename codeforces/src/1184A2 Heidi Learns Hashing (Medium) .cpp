//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
枚举 n 的所有正因数 i，为每个因数分配 i 个累加位（v[i] 长度 i），并存入 f
对字符串每个位置 i（0-based），对每个因数 it，把该位置的比特异或进 v[it][i % it]（按模 it 分组）。
含义：把字符串映射到长度 it 的周期序列，每个同余类内所有比特异或得到 v[it][j]（奇数个 1 为 1）
对每个因数 it，将该因数各同余类的异或结果做 按位或，得到 p[it]：只要该周期内任一位置异或结果为 1，则 p[it] 为 1（表示这个周期长度下"有问题"，即不能通过它消成全 0）
遍历每个起点 i，取 g = gcd(i, n)；若 p[g] == 0（即该最大公约数周期下不存在问题位），则此起点可使整串通过若干循环移位/翻转化为全 0，计入答案。
ans += !p[gcd(i,n)] 也就是统计满足 p[gcd(i,n)] == 0 的位置个数

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 2e5+5;
int n, p[N], ans;
string s;
vector<int> v[N], f;
int main() {
    fast;
    cin >> n >> s;
    rep(i,n) if (n%i == 0) v[i].resize(i), f.push_back(i);
    for (int i = 0; i < s.size(); i++)
        for (auto it : f) v[it][i%it] ^= s[i]-'0';
    for (auto it : f)
        for (int j = 0; j < it; j++) p[it] |= v[it][j];
    rep(i,n) ans += !p[__gcd(i,n)];
    cout << ans << '\n';
    return 0;
}