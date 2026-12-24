//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
由求根公式，判定根为：

(-b ± √(b²-4ac)) / 2
= (2n+3 ± √((2n+3)² - 4(n²+n-2k))) / 2
算判别式：

(2n+3)² - 4(n²+n-2k)
= 4n²+12n+9 - 4n²-4n+8k
= 8n + 9 + 8k
所以根是：

x = (2n+3 ± √(8n+9+8k)) / 2
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

int ksm(int a, int b) {
    int ans = 1;
    while (b) {
        if (b&1) ans*=a;
        a*=a; b>>=1;
    }
    return ans;
}
int n, k;
signed main() {
    fast;
    cin >> n >> k;
    int a = 1, b = -2*n-3, c = ksm(n,2)+n-2*k;
    int x1 = (-b+sqrt(ksm(b,2)-4*a*c))/(2*a);
    int x2 = (-b-sqrt(ksm(b,2)-4*a*c))/(2*a);
    if (x1 <= n) cout << x1; else cout << x2;
    return 0;
}