//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
先升序排序，再取 A[i] = A[n] - A[i]，即把所有元素翻转成降序（原最大值变 0）。这样后续比较大小方向一致。
id[i]=i 是"当前位下的稳定次序数组"，由 cmp 重排
按元素低 x 位（0..x-1 位）的数值升序稳定排序。
x 由外层 for (int k=0; k<=M-5; k++) x=k; 控制，即第 k 步看 k 位以内的值排序。
f[k+1][z]：处理完前 k 位后，prefix（高 k 位部分）中落在左半边且位为 1 的数量为 z 时的最少交叉代价。
这里 f 初始化为很大（INF），f[0][0]=0
按 k 位以下值稳定排序 id。
sum[0/1][i] 统计前 i 个元素中第 k 位为 0 / 1 的个数
两个分支代表 归并排序在当前位上的选择：

分支一：不交换两半 → 左半边放前 n−i 个、右半边放后 i 个，代价 w 是此时跨半的逆序数（第 k 位为 1 的落在左半、0 落在右半的计数，即此位贡献的交叉序对）。
分支二：交换两半 → 左半边放后 i 个（即把两半调换），代价是另一方向的交叉计数。
z 记录转移后"第 k 位为 1 的元素里有多少被放到左半边"，作为下一层状态。
处理完整 61 位后，状态 z=0 表示"高 61 位为 1 的全在右半边"，即完全有序、无剩余逆序 → 对应的最小总交叉代价即为答案。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define int long long
using namespace std;

constexpr int N = 1e5+5, M = 65;
int A[N], x;
bool cmp(int a, int b) { return (A[a]&(1ll<<x)-1) < (A[b]&(1ll<<x)-1); }

int n, id[N], f[62][N], sum[2][N];
signed main() {
    fast;
    cin >> n;
    rep(i,n) cin >> A[i];
    sort(A+1,A+n+1);
    rep(i,n) A[i] = A[n] - A[i], id[i] = i;
    memset(f,63,sizeof(f)); f[0][0] = 0;
    for (int k = 0; k <= M-5; k++) {
        x = k;
        sort(id+1,id+n+1,cmp);
        rep(i,n) {
            sum[0][i] = sum[0][i-1], sum[1][i] = sum[1][i-1];
            sum[(A[id[i]]>>k)&1][i]++;
        }
        for (int i = 0; i <= n; i++) {
            int w, z;
            //不交换：左半边前 n-i 个，右半边后 i 个
            w = sum[1][n-i]+sum[0][n]-sum[0][n-i], z = sum[1][n]-sum[1][n-i];
            f[k+1][z] = min(f[k+1][z],f[k][i]+w);
            //交换：左半边取后 i 个，右半边取前 n-i 个
            w = sum[0][n-i]+sum[1][n]-sum[1][n-i], z = n-sum[0][n-i];
            f[k+1][z] = min(f[k+1][z],f[k][i]+w);
        }
    }
    cout << f[61][0] << '\n';
    return 0;
}