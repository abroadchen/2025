//
// Created by Psy.C on 2026/12/15.
//

/**
真正学会的起点..
随机选枢轴 k，用二分 find 找到它取值为 v 的横坐标 p。因为直线单调，若 f 是递增的线段，find 用 query 二分出满足 f_k(x)=v 的 x=p。
在 x=p 处插值所有其他元素：值大于 v 的进 X（上方），小于 v 的进 Y（下方），等于 v 的进 P（与枢轴在 p 处共线/相交）。
用 P（共线组）补足：若 X 不够 cnt，就取 P 的尾部补进 X；其余 P 归入 Y
这是典型的 QuickSelect 式分治：split 效果等价于"找到集合里第 (cnt+1) 小的那条线在 v 高度处的某种分界"，并把集合精确分成大小为 cnt 和剩余两组
宏观上：把纵坐标区间 [vl, vr] 按集合大小 m 均分，取中位高度 v；
用 split 把 m 个元素分成上半 m/2 和下半 m/2，并得到分界横坐标 mid；
递归处理上下两半，横坐标被 mid 切开，纵坐标被 v 切开——同时按横纵两维划分；
最终每个元素得到一个唯一的矩形（区间）[ansl[i], ansr[i]]。
这本质是把一个 n 条直线按"值域大小次序"正确地二分，类似构造一个二分排列/完美匹配——最终每条直线拿到唯一的横坐标区间，保证在排序意义下各线互不冲突
初始横坐标范围 [0, 1e18]，纵坐标 [0, l]；
交互过程先发 ? 查询，最后发 ! 并输出每个元素还原出的区间。
*/
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1005;
int n;
long long l;
long long query(int k, long long x) {
    printf("? %d %lld\n", k, x);
    fflush(stdout);
    long long v; scanf("%lld", &v);
    return v;
}
long long find(int k, long long v, long long l, long long r) {
    while (l < r) {
        long long mid = (l + r) >> 1;
        long long val = query(k, mid);
        if (val < v) l = mid + 1;
        else if (val > v) r = mid - 1;
        else return mid;
    }
    return l;
}
mt19937 Rand(chrono::system_clock::now().time_since_epoch().count());
long long split(vector<int> s, long long v, int cnt, long long l, long long r,
        vector<int> &x, vector<int> &y) {
    int k = s[Rand() % s.size()];//随机选一个"枢轴"元素
    long long p = find(k, v, l, r);//二分：找枢轴直线取值为 v 的横坐标 p
    vector<int> X, Y, P = { k };
    for (auto i : s) if (i != k) {
        long long val = query(i, p);//在 p 处查其他直线的值
        if (val > v) X.push_back(i);//值>v → 放在上面组
        if (val < v) Y.push_back(i);
        if (val == v) P.push_back(i);//值恰等于 v → 待定组，若干直线在此相交
    }
    while (X.size() < cnt && !P.empty()) X.push_back(P.back()), P.pop_back();
    while (!P.empty()) Y.push_back(P.back()), P.pop_back();
    if (X.size() == cnt) {//恰好分成两组，直接返回横坐标 p
        for (int i : X) x.push_back(i);
        for (int i : Y) y.push_back(i);
        return p;
    }
    if (X.size() > cnt) {//上面组太大 → 只需要缩上组的量，递归只针对 X
        for (int i : Y) y.push_back(i);
        return split(X, v, cnt, l, r, x, y);
    }
    for (int i : X) x.push_back(i);
    return split(Y, v, cnt - X.size(), l, r, x, y);//上面组不够 → 固定 X，补下面
}
long long ansl[MAXN], ansr[MAXN];
void solve(vector<int> s, long long l, long long r, long long vl, long long vr) {
    if (s.size() == 0) return;
    if (s.size() == 1) {//只剩一个元素：它的区间就是 [l, r]
        ansl[s[0]] = l, ansr[s[0]] = r;
        return;
    }
    int m = s.size();
    long long d = (vr - vl) / m;
    long long v = vl + d * (m >> 1);//取"高度"的中点
    vector<int> x, y;
    long long mid = split(s, v, m >> 1, l, r, x, y);//分成上下两半
    //上半部分 → 高度 vl..v 下半部分 → 高度 v..vr
    solve(x, l, mid, vl, v), solve(y, mid, r, v, vr);
}
int main() {
    scanf("%d%lld", &n, &l);
    vector<int> s;
    for (int i = 1; i <= n; i++)
        s.push_back(i);
    solve(s, 0, 1000000000000000000, 0, l);
    printf("!\n");
    for (int i = 1; i <= n; i++) {
        printf("%lld %lld\n", ansl[i], ansr[i]);
    }
    return 0;
}