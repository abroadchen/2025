//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
前两个 if：p=0 时本窗口计数从 0 开始；p<k（还没满 k）时继承前一位的计数。
最后：若位置 p 上的字符与对应循环目标不同，则计数 +1。
把上一窗口计数复制给当前窗口（dp[p][j] = dp[p-1][j]）；
若滑出的字符 s 在上一窗口里"被算作不匹配"（a[s] != c[(s+j)%3]），则其贡献要减掉 → 计数 -1。
k==1：长度为 1 的子串任意单个字符都满足三种循环串之一（R/G/B 都出现在 c 中），无需修改 → 输出 0。
初始化：右端 t 从 0 到 k-1 逐位 insert，构造出第一个完整窗口；此时窗口右端是 t-1=k-1。
取三种偏移的最小值更新 ans。
滑动：get(h,t) 把左端 h 滑出（注意此时传入的 p=t，把 dp[t] 作为"滑出后的窗口"），再 insert(t) 加入新右端 t，得到新窗口 dp[t]。更新 ans
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 2e5+5;

int dp[N][10], k;
char a[N], c[] = {'R','G','B'};
void insert(int p) {
    for (int j = 0; j < 3; j++) {
        if (p == 0) dp[p][j] = 0;
        else if (p > 0 && p < k) dp[p][j] = dp[p-1][j];
        if (a[p] != c[(p+j)%3]) dp[p][j]++;
    }
}
void get(int s, int p) {
    for (int j = 0; j < 3; j++) {
        dp[p][j] = dp[p-1][j];
        if (a[s] != c[(s+j)%3]) dp[p][j]--;
    }
}

int n;
int main() {
    fast;
    int q; cin >> q;
    while (q--) {
        cin >> n >> k >> a;
        if (k == 1) cout << "0\n";
        else {
            int h = 0, t = 0;
            while (t < k) { insert(t); t++; }//初始化第一个窗口 [0..k-1]
            int ans = k;
            ans = min(min(min(dp[t-1][0],dp[t-1][1]),dp[t-1][2]),ans);
            while (t < n) {
                get(h,t); insert(t);//移除 left=h 加入 right=t
                ans = min(min(min(dp[t][0],dp[t][1]),dp[t][2]),ans);
                t++; h++;
            }
            cout << ans << '\n';
        }
    }
    return 0;
}