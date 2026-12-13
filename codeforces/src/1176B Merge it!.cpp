//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
余 0 的数不需要操作，直接算进 ans（这里 ans 先当作"已满足的个数"计数，后面累加的是"通过操作使个数增加的步数部分"——严格说这里的 ans++ 更多是占位计数，最终 ans 合并统计）。
高阶理解：y=余1个数，z=余2个数
取 min(y,z)：把余1与余2两两配对。每对中：余1数 +1 可整除、余2数 +1 也可整除，一共 2 步让 2 个数满足。所以配对数 ans += min(y,z)。
剩下的同类余数（都是余1 或都是余2，共 max-min 个）：
三个余1 各 +1 → 都能整除（共3步，3个数满足）；或
三个余2 各 +1 → 也能整除。
所以 ans += 剩余个数/3（向下取整，因为 3 个一组）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

ll T, n;
int main() {
    fast;
    cin >> T;
    while(T--) {
        cin >> n;
        ll a, ans = 0, y = 0, z = 0;
        for (int i = 0; i < n; i++) {
            cin >> a;
            if (a%3 == 0) ans++;
            else if (a%3 == 1) y++;
            else if (a%3 == 2) z++;
        }
        if (y <= z) { ans += y; z -= y; ans += z/3; }
        else { ans += z; y -= z; ans += y/3; }
        cout << ans << '\n';
    }
    return 0;
}