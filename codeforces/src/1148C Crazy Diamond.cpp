//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
a[i]：位置 i 上的值。
p[x]：值 x 当前所在的位置（p 是 a 的逆映射）。
v：记录每一步"交换哪两个位置"
交换位置 x、y 上的值。
同步更新 p（逆映射）：交换后 p[a[y]]=y, p[a[x]]=x。
把这次交换 (y,x) 记入 v
读入排列，建立位置→值的数组 a 和 值→位置 的数组 p
n=2 时直接判断是否已排好：若位置 1 不是 1（即需要交换），输出一次交换 1 2；否则输出 0
目标：把位置 i 放值 i（前半部分），位置 n-i+1 放值 n-i+1（后半部分，从中间往两边处理）。

关键技巧是 "用位置 1 和位置 n 作为中转站" —— 因为 1 和 n 相距较远（≥ n/2），可以规避"相邻小步已经排序区域"的限制。

若待处理的值与目标位置在同一半区（且已在该半区一侧），直接用中转站做两到三步交换。
若跨半区且距离 ≥ n/2，可一步直接交换（init 一次即可）。
若跨半区但距离 < n/2，则借两个端点中转，做 3 步交换。
先输出交换次数（v.size()），再按"小位置 大位置"格式逐一输出每步交换

把位置 p[i] 和位置 n 的值交换 → 值 i 被搬到位置 n（最右端，当作暂存）。
把位置 i 和位置 n 的值交换 → 值 i 从位置 n 搬回位置 i。✔ 归位完成
init(p[i], 1)：值 i 从 p[i] 搬到位置 1（最左端暂存）。
init(p[i], n)：把位置 p[i]（现在放着别的东西）与位置 n 交换，清出中转空间。注意此时 p[i] 位置上已经没有值 i 了，这个 init 是在处理"位置 p[i]"这个位置而非值 i。
init(p[i], i)：把位置 p[i] 与位置 i 交换，将值……（被搬到中转位置的元素）最终归位到 i。✔

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ii pair<int, int>
using namespace std;

constexpr int N = 1e6+10;

int a[N], p[N];
vector<ii> v;
void init(int x, int y) {
    swap(a[x], a[y]); swap(x,y);
    p[a[y]] = y; p[a[x]] = x;
    v.emplace_back(y,x);
}

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int main() {
    fast;
    int n = rd();
    for (int i = 1; i <= n; i++) a[i] = rd(), p[a[i]] = i;
    if (n == 2) {
        if (a[1] != 1) { cout << "1\n"; cout << "1 2\n"; }
        else cout << "0\n";
        return 0;
    }
    for (int i = n/2; i; i--) {
        if (a[i] != i) {
            if (p[i] <= i) { init(p[i],n); init(i,n); }
            else {
                if (abs(p[i]-i) >= n/2) init(p[i],i);
                else { init(p[i],1); init(p[i],n); init(p[i],i); }
            }
        }
        if (a[n-i+1] != n-i+1) {
            if (p[n-i+1] >= n-i+1) { init(p[n-i+1],1); init(n-i+1,1); }
            else {
                if (abs(p[n-i+1]-(n-i+1) >= n/2)) init(p[n-i+1],n-i+1);
                else {
                    init(p[n-i+1],n); init(p[n-i+1],1);
                    init(p[n-i+1],n-i+1);
                }
            }
        }
    }
    cout << v.size() << '\n';
    for (auto [fst, snd] : v)
        cout << min(fst,snd) << ' ' << max(fst,snd) << '\n';
    return 0;
}