//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
a[1..n]:已排序的整数角度/位置刻度。
now:双指针里的左端位置(单调递增)。
用 double ans 存最大张角
n 个障碍点, d 为某几何距离 读 n 个递增整数
① 对每次询问 x,先推进左指针
维护 now:指向第一个 a[now] < x 的最大下标。
即把左边界推进到"小于 x"的范围内,保证 l = now 表示 x 左边的点
② 特判"理想角度" π 和 π/2
若 x 左边紧邻 x-1、右边紧邻 x,即 x 恰好被两个单位间隔相邻点夹住 → 张角可达 π(整半圆)。
为什么? 若左右各有一个单位距离的点,则从 x 出发张角接近 180°。
若只满足一侧(x-1 在左 或 x 在右)→ 张角为 π/2
③ 一般情况:初始化最大角
atan2(1.0, dx) 计算的是张角的一半角的反正切:当一个点距 x 的横向距离为 dx、纵向距离为 1(单位)时,该点与 x 连线和过 x 水平线的夹角为 atan(1/dx)。
所以 atan2(1.0, 远度) 表示右边最近点贡献的角和左边最近点贡献的角(注意左右略有差异 x-a[now]-1)。
初始 ans 取左右两边各自能形成的最大角
④ 双指针扩展窗口,寻找更大张角
l = now,r = now+1:窗口 [l, r],分别向左右扩展。
窗口宽度上限 (d+5)*4:一个启发式剪枝,保证搜索范围有限。
d1 = a[r]-x(右点到 x 距离),d2 = x-a[l]-1(左点到 x 距离)。
当 d1 与 d2 满足 相等/差1 时,左右两点的横向距离达到"平衡",此时张角最大 = 2 * atan(1 / max(d1,d2))(两个角各为 atan(1/max),正好构成以 x 为圆心、过两点的最大张角)。
若 d1 < d2(右边太近),右移 r 增大 d1;否则左移 l 增大 d2 —— 双向扩展逼近平衡
每次询问,左指针 now 只单调前移(总 O(n)),而窗口双指针每次查询最多扫 O(窗口大小)。
总体接近 O(n + m·k),k 是每次窗口扫描长度(受剪枝限制)。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define pi acos(-1.0)
using namespace std;

constexpr int N = 2e5+5;
int n, d, a[N], m, now;
double ans;
int main() {
    fast;
    cin >> n >> d;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> m;
    while (m--) {
        int x; cin >> x;
        while (now < n && a[now+1] < x) now++;
        if (a[now] == x-1 && a[now+1] == x) { printf("%.11lf\n",pi); continue; }
        if (a[now] == x-1 || a[now+1] == x) { printf("%.11lf\n",pi/2); continue; }
        int l = now; ans = 0;
        if (now != n) ans = max(ans,atan2(1.0,a[now+1]-x));
        if (now != 0) ans = max(ans,atan2(1.0,x-a[now]-1));
        int d = min(a[now+1]-x,x-a[now]-1), r = now+1;
        while (r <= n && l >= 1 && a[r]-a[l] <= (d+5)*4) {
            int d1 = a[r]-x, d2 = x-a[l]-1;
            if (d1 == d2+1 || d2 == d1+1 || d1 == d2) {
                ans = max(ans,atan2(1.0,max(d1,d2))*2);
                break;
            }
            if (d1 < d2) r++; else l--;
        }
        printf("%.11lf\n",ans);
    }
    return 0;
}