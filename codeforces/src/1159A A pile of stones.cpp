//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
a：每次读入的单个字符；
n：字符个数；
ans：当前统计值。
- 的处理带限制：else if (ans > 0) ans--;
即 - 只能把值降到 0，但不能降到负数（0 之后再遇到 - 就什么也不做）。
最后的 max(ans, 0) 是冗余保护：因为前面已经保证了 ans 不会为负，max(ans,0) 在这里实际上恒等于 ans，只是作者加了一层保险。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

char a;
int n, ans;
int main() {
    fast;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> a;
        if (a == '+') ans++;
        else if (ans > 0) ans--;
    }
    cout << max(ans,0) << '\n';
    return 0;
}