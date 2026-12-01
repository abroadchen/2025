//
// Created by Psy.C on 2026/11/30.
//

/**
真正学会的起点..
N = 1550	数组长度上限
a[N]	原数组
k	不同子段和的计数（id 分配器）
ans	最大不相交子段个数
p	对应达到 ans 的那个子段和
res	存所有出现过的不同子段和
mp	子段和 → id 映射
v[id]	id 对应的所有区间 (右端点, 左端点)
rep(i,n)	枚举左端点 i
int sum = 0	每轮从 i 开始累加
for (j = i; j <= n; j++)	枚举右端点 j
sum += a[j]	前缀和式累加，得子段 [i..j] 的和
res.insert(sum)	记录该和值（去重）
if (!mp[sum]) mp[sum] = ++k	首次遇到该和 → 分配新 id k
v[mp[sum]].emplace_back(j, i)	存入区间 (右端点 j, 左端点 i)
ranges::sort(v[mp[sum]])	按 (右端点, 左端点) 排序——按右端点升序
now = 0	当前已选区间的最右边界
sm = 0	该和值能选的最多区间数
for (auto [fst, snd] : ...)	fst=右端点, snd=左端点
if (snd > now)	左端点 > 当前右边界 → 不重叠，可选
now = fst	更新最右边界为该区间右端点
sm++	选中数 +1
if (sm > ans)	更新全局最大及对应的和值 p
cout << ans	输出最大不相交子段个数
for(auto [fst,snd] : v[mp[p]])	遍历最优和值 p 的所有区间（已排序）
if (snd > now)	同样是贪心：等一等，now 初始为 0
now = fst	更新右边界避免重叠
cout << snd << ' ' << fst	输出该区间 左端点 右端点
注意：这里 now 初始为 0（不是上一层的 now），重新跑一遍贪心生产出实际区间。因为 v[mp[p]] 仍按右端点有序，结果与第二段算出的最优解一致，逐个打印即可
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define int long long
#define ii pair<int,int>
using namespace std;

constexpr int N = 1550;
int n, a[N], k, ans, p;
set<int> res;
unordered_map<int, int> mp;
vector<ii> v[N*N];
signed main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i];
    rep(i,n) {
        int sum = 0;
        for (int j = i; j <= n; j++) {
            sum += a[j]; res.insert(sum);
            if (!mp[sum]) mp[sum] = ++k;
            v[mp[sum]].emplace_back(j,i);
        }
    }
    for (auto sum : res) {
        ranges::sort(v[mp[sum]]);
        int now = 0, sm = 0;
        for (auto [fst, snd] : v[mp[sum]])
            if (snd > now) now = fst, sm++;
        if (sm > ans) { ans = sm; p = sum; }
    }
    cout << ans << '\n';
    int now = 0;
    for (auto [fst, snd] : v[mp[p]])
        if (snd > now) {
            now = fst;
            cout << snd << ' ' << fst << '\n';
        }
    return 0;
}