//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
每组读入 k 个物品，按种类 c（1/2/3）分别存到三个桶，按价值从大到小排序（贪心准备取最大值）
node{num, sum, mx}：
num = 本批次选的物品个数；
sum = 这批物品的价值总和；
mx = 其中的最大价值（用于满 10 时的 bonus）。
成员结构是一个基数为 10 的"批次"：
只取 1 个（同类最高价）；
同一类可取 2 个、3 个（取前几大）；
不同类（c1+c2）各取最高价。
dp[l] = 已选物品总个数 mod 10 = l 时能拿到的最大价值。
转移：从旧个位 l，新加一批 d 个。若 d+l >= 10 说明凑满一个 10，额外奖励 mx（该批次最大价值）；y=(d+l)%10 为新个位。
ndp[y] = max(ndp[y], dp[l]+sum)
取所有个位状态里的最大值。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; ++i)
#define int long long
#define vi vector<int>
using namespace std;

constexpr int inf = 1e18;
struct node { int num, sum, mx; };
int n;
vi dp(10,-inf);
signed main() {
    fast;
    cin >> n; dp[0] = 0;
    rep(i,n) {
        int k, c, d; cin >> k;
        vi c1, c2, c3;
        rep(j,k) {
            cin >> c >> d;
            if (c == 1) c1.push_back(d);
            if (c == 2) c2.push_back(d);
            if (c == 3) c3.push_back(d);
        }
        ranges::sort(c1, greater<>());
        ranges::sort(c2, greater<>());
        ranges::sort(c3, greater<>());
        vector<node> t; t.push_back({0,0,0});//num=0: 本组不选
        if (!c1.empty()) t.push_back({1,c1[0],c1[0]});//选 1 个 c1 最大
        if (!c2.empty()) t.push_back({1,c2[0],c2[0]});//选 1 个 c2 最大
        if (!c3.empty()) t.push_back({1,c3[0],c3[0]});//选 1 个 c3 最大
        if (c1.size() >= 2) t.push_back({2,c1[0]+c1[1],c1[0]});//选 2 个 c1（前两大）
        if (c1.size() >= 3) t.push_back({3,c1[0]+c1[1]+c1[2],c1[0]});//选 3 个 c1（前三大）
        if (!c1.empty() && !c2.empty())
            t.push_back({2,c1[0]+c2[0],max(c1[0],c2[0])});//c1最大+c2最大
        vi ndp(10,-inf);
        for (int l = 0; l < 10; l++) {
            if (dp[l] == -inf) continue;
            for (auto x : t) {
                int d = x.num, sum = x.sum, mx = x.mx;
                if (d+l >= 10) sum += mx;
                int y = (d+l)%10;
                ndp[y] = max(ndp[y],dp[l]+sum);
            }
        }
        dp = ndp;
    }
    int ans = 0;
    for (int l = 0; l < 10; l++) ans = max(ans, dp[l]);
    cout << ans << '\n';
    return 0;
}