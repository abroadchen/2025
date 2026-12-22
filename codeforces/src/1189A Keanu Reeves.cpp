//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
读两次——第一次读入可能是 n（长度）被丢弃，第二次真正读入 01 串。常见写法（第一项是 n，读掉不用）
用标准库 count 分别数出 1 和 0 的个数。
若整串 0、1 数量不同 → 整串就是合法的一段，输出段数 1 和整串。
当 c1 == c0：
输出 2（两段）。
第一段取原串第一个字符 s[0]（只有 1 个字符，0/1 数量必然不相等）。
把第一个字符删掉，剩下 s 作为第二段。
为什么第二段也必然合法？ 原串 0=1，去掉第一个字符后，剩下串的两类计数必然不等（因为总数从相等变为差 1）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

string s;
int main() {
    fast;
    cin >> s >> s;
    int c1 = count(s.begin(), s.end(), '1'),
    c0 = count(s.begin(), s.end(), '0');
    if (c1 != c0) cout << "1\n" << s << '\n';
    else {
        cout << "2\n";
        cout << s[0] << ' ';
        s.erase(s.begin());
        cout << s << '\n';
    }
    return 0;
}