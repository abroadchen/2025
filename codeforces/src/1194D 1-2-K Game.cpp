//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
当 k 不是 3 的倍数时，k ≡ 1 或 2 (mod 3)，那么"取 1、2、k 个"三种操作对 n mod 3 的影响都能覆盖（-1, -2, -(1或2) mod 3），于是整个游戏只由 n mod 3 决定。

n % 3 != 0：先手必胜（可把 n 取到 3 的倍数）。
n % 3 == 0：先手必败（任何操作都让 n 变为非 3 倍数，后手可夺回）。
（标准"每次取 1-2 个，能取到 3 的倍数"的巴什博弈变体，核心模 3 结论。）
先把 n 对 k+1 取模（利用巴什博弈的循环节：k+1 是一个完整"回合"的周期）。
然后判断：n % 3 != 0 或 n == k → Alice；否则 Bob。
为什么两组条件？
当 k 是 3 的倍数，k ≡ 0 (mod 3)。这时"取 k 个"对标模 3 没有影响（−0 mod 3），所以需要单独考虑"一次取 k 个"这个动作。
取模 k+1：因为用巴什博弈思想，k+1 个石子是一个必败周期（对手总能响应你刚取的数，填补到 k+1）。超过 k+1 的部分无影响，先只看 n mod (k+1)。
在 n < k+1 的范围里：
n == k：恰好能一步取 k 个获胜 → Alice 必胜。
n % 3 != 0：跟情况 1 一样，模 3 判断，非 3 倍数则 Alice 胜。
其余（n%3==0 且 n!=k）→ Bob 胜。
注意：由于 n 已经对 k+1 取模，n 的取值范围是 0..k，所以 n==k 的判断也覆盖了"取 k 个正好赢"这一唯一特例
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int T, n, k;
int main() {
    fast;
    cin >> T;
    while (T--) {
        cin >> n >> k;
        if (k%3) cout << (n%3?"Alice":"Bob") << '\n';
        else {
            n %= k+1;
            cout << (n%3||n==k?"Alice":"Bob") << '\n';
        }
    }
    return 0;
}