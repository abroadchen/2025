//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
cin >> a[0]：把用户输入的值存入下标 0（覆盖原来的 0）。
cout << a[a[0]+1]：用 输入值 + 1 作为新下标，输出该位置预存的值
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int a[] = {0,15,14,12,13,8,9,10,11,0,1,2,3,4,5,6,7};
int main() {
    fast;
    cin >> a[0];
    cout << a[a[0]+1];
    return 0;
}