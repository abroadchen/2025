//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
num=1 表示至少包含位置 pos 自己（最开始取的一个也算）。
从 pos 往后扫，只要 a[i] < a[i+1]（严格递增）就 num++，一旦遇到不递增（a[i] >= a[i+1]）就 break。
返回从 pos 起向右能连续严格取多长。(注: a[n+1] 为 0，遇到末尾自动 break，不影响)
同理 num=1 算上 pos 自己。
从 pos 往前（向左）扫，只要 a[i] < a[i-1] 就一直 num++。
返回从 pos 起向左能连续严格取多长。(注: a[0] 为 0，到底自动 break)
str 记录取法(L/R)；l,r 双指针；x 当前序列末尾值（严格递增下界）
指针未越界且未交叉时继续
当 a[l]==a[r] 且 a[l]>x（都能接到序列后）时：
t1=pre(l)（从 l 向右能连取的 L 段长），t2=suf(r)（从 r 向左能连取的 R 段长）。
若 t1 > t2：取左端方向，把 a[l..l+t1-1] 这一段全部记为 'L'，然后 break。
否则取右端方向：把 a[r] 向左的 t2 段全部记为 'R'，然后 break。
取完后直接 break，因为取完一侧后，另一侧剩余同值元素必然 < x 无法再接，序列到此结束
左端 a[l]>x 能取时：
若右端也满足 a[r]<a[l] && a[r]>x（右端更小且可取）→ 取较小的右端：'R'，更新 x，r--。
否则取左端 'L'
左端不能取、右端能取时：
若左端满足 a[l]<a[r] && a[l]>x（更小且可取）→ 取较小的左端 'L'。
否则取右端 'R'。
若前面三种情况都没进入（f 保持 1），即两端都不能取，break 退出。
输出取法长度和 L/R 序列
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; i++)
#define per(i,j,k) for (int i=j; i>=k; i--)
using namespace std;

constexpr int N = 2e5+10;
int n, a[N];
int pre(int pos) {
    int num = 1;
    rep(i,pos,n) { if (a[i] < a[i+1]) num++; else break; }
    return num;
}
int suf(int pos) {
    int num = 1;
    per(i,pos,1) { if (a[i] < a[i-1]) num++; else break; }
    return num;
}

string str;
int main() {
    fast;
    cin >> n;
    rep(i,1,n) cin >> a[i];
    int l = 1, r = n, x = 0;
    while (l <= r && l <= n && r >= 1) {
        int f = 1;
        if (a[l] == a[r] && a[l] > x) {
            f = 0;
            int t1 = pre(l), t2 = suf(r);
            if (t1 > t2) {
                rep(i,l,l+t1-1) str += 'L';
                break;
            }
            per(i, r, r - t2 + 1) str += 'R';
            break;
        }
        if (a[l] > x) {
            f = 0;
            if (a[r] < a[l] && a[r] > x) { str += 'R'; x = a[r]; r--; }
            else { str += 'L'; x = a[l]; l++; }
        } else if (a[r] > x) {
            f = 0;
            if (a[l] < a[r] && a[l] > x) { str += 'L'; x = a[l]; l++; }
            else { str += 'R'; x = a[r]; r--; }
        }
        if (f) break;
    }
    cout << str.size() << '\n';
    cout << str << '\n';
    return 0;
}