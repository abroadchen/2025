//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
line=1e5：定义数的绝对值上限，题目里 |x| ≤ 1e5。
siz=200001：把整数 [-100000, +100000] 映射成线段树下标 [1, 200001]。
a[N]：存原始 n 个数，最后要被逐个处理
add(x)：把 -1e5 映射到下标 1，把 1e5 映射到下标 200001。
del(x)：反过来，把下标还原回真实整数。
这两个函数让程序能做到"区间操作"，即对一段连续的真实整数值区间统一处理
每个节点维护：
cnt：（代码里实际没使用，是冗余字段）‍
cov：赋值标记（-1 / 0 / 1，表示整段被统一赋成哪个符号）
rev：取反标记（bool，若为 1 表示整段符号需要取反）
当父节点带 cov（赋值）时，把值传给两个子节点，并清掉子节点的 rev——因为"赋一个确定符号"后，之前的取反标记就没意义了。
当父节点带 rev 时，把取反标记下传到两个子节点（异或叠加）。
子树操作前一定要先 pushDown，保证子节点标记是最新的（用于后续修改/查询前的统一）
把区间 [L,R] 内的所有值符号取反。
若节点区间完全被询问覆盖，直接对 rev 打标记（惰性），不必深入。
把区间 [L,R] 内所有值统一赋为符号 val（val 是 ±1）。
若区间完全覆盖，则清 rev 并设 cov=val（因为赋值会把取反覆盖掉）
遍历到叶子 l，取出该位置的真实整数 del(l)。
若被 cov 赋值过（值为 ±1），答案 = 符号 × 绝对值；否则答案 = 原值。
若再被 rev 取反过，则对结果取负号。
把每个下标下的结果存进 ans，供最后按原 a[i] 输出

当 x≥0 时，a>x 等价于 |a|>x，即 a 落在 (x, +1e5]（正侧）或 [-1e5, -x-1]（负侧）。
对这两段统一赋值为负（符号取反后变负）
当 x<0 时，a>x 覆盖更广。中间段 (x, -x-1) 用取反（因为它横跨正负），两端的极值段用赋值置负
当 x≤0 时，a<x 等价于 |a|<-x，落在 [-1e5, x-1] 和 (-x+1, 1e5]，统一置为正。
当 x>0 时，a<x 的中间段 (-x+1, x-1) 取反，两端极值段置正
先对整个线段树做一次 query，把懒标记落实到每个位置的最终结果。
对每个原始数字 a[i]，用 add(a[i]) 找到其在数组 ans 中对应下标，输出处理后的结果。
*/
#include<bits/stdc++.h>
using namespace std;

const int N=1e5+5;
const int line=1e5;
const int siz=(line<<1)+1;
int n;
int a[N];
int add(int x){ return x+line+1; }
int del(int x){ return x-line-1; }
struct segtree{ int cnt,cov;bool rev; } tr[(siz<<2)+5];
#define lc id<<1
#define rc id<<1|1
void pushDown(int id){
	int cov=tr[id].cov;
	if(cov){
		tr[lc].cov=tr[rc].cov=cov;
		tr[lc].rev=tr[rc].rev=0;
		tr[id].cov=0;
	}
	if(tr[id].rev){
		tr[lc].rev^=1;tr[rc].rev^=1;
		tr[id].rev=0;
	}
}
void modify_rev(int id,int l,int r,int L,int R){
	if(L<=l && r<=R){ tr[id].rev^=1; return; }
	int mid=(l+r)>>1;
	pushDown(id);
	if(L<=mid) modify_rev(lc,l,mid,L,R);
	if(R>mid) modify_rev(rc,mid+1,r,L,R);
}
void modify_cov(int id,int l,int r,int L,int R,int val){
	if(L<=l && r<=R){ tr[id].rev=0; tr[id].cov=val; return; }
	pushDown(id);
	int mid=(l+r)>>1;
	if(L<=mid) modify_cov(lc,l,mid,L,R,val);
	if(R>mid) modify_cov(rc,mid+1,r,L,R,val);
}
int ans[siz+5];
void query(int id,int l,int r){
	if(l==r){
		if(tr[id].cov) ans[l]=tr[id].cov*abs(del(l));
		else ans[l]=del(l);
		if(tr[id].rev) ans[l]=-ans[l];
		return;
	}
	int mid=(l+r)>>1;
	pushDown(id);
	query(lc,l,mid);query(rc,mid+1,r);
}
int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int q; cin>>n>>q;
	for(int i=1;i<=n;i++) cin>>a[i];
	while(q--){
		char op;int x;
		cin>>op>>x;
		if(op=='>'){
			if(x>=0){
				if(x<line){
					modify_cov(1,1,siz,add(x+1),add(line),-1);
					modify_cov(1,1,siz,add(-line),add(-x-1),-1);
				}
			}
			else{
				modify_rev(1,1,siz,add(x+1),add(-x-1));
				modify_cov(1,1,siz,add(-x),add(line),-1);
				modify_cov(1,1,siz,add(-line),add(x),-1);
			}
		}
		else{
			if(x<=0){
				if(x>-line){
					modify_cov(1,1,siz,add(-line),add(x-1),1);
					modify_cov(1,1,siz,add(-x+1),add(line),1);
				}
			}
			else{
				modify_rev(1,1,siz,add(-x+1),add(x-1));
				modify_cov(1,1,siz,add(x),add(line),1);
				modify_cov(1,1,siz,add(-line),add(-x),1);
			}
		}
	}
	query(1,1,siz);
	for(int i=1;i<=n;i++) cout<<ans[add(a[i])]<<" ";
	cout<<"\n";
	return 0;
}