// 整数二分与最大平均值
// 寻找最后一个不满足 check 的整数；O(log 区间长度) 次 check
// 0<=l<r，l+r 不溢出；check 先假后真，端点为假/真哨兵
#include<bits/stdc++.h>

using namespace std;
using ll = long long;

// 在题目代码中定义 check；真表示答案应向左找。
bool check(ll mid);

ll binary_search(ll l, ll r){
    while(l+1!=r){
        ll mid = (l+r)>>1;
        if(check(mid)) r = mid;
        else l = mid;
    }
    return l;
}

// 单独使用 max_average 时只需复制下面的函数。
// a[1..n] 中长度至少为 d 的连续子数组的最大平均值，1<=d<=n。
// 例：long double a[] = {0,-2,4,1}; max_average(a,3,2) 得到 2.5。
// 判定平均值 >= mid 等价于减去 mid 后存在非负子段和；前缀和用 long double。
// 二分 80 轮，时间 O(80n)，额外空间 O(n)，每次调用独立。结果为浮点近似值。
long double max_average(const long double a[], int n, int d){
    auto bounds = minmax_element(a+1,a+n+1);
    long double l = *bounds.first, r = *bounds.second;
    vector<long double> pre(n+1);
    for(int step=0; step<80; step++){
        long double mid = (l+r)/2;
        for(int i=1; i<=n; i++) pre[i] = pre[i-1]+(a[i]-mid);
        long double mn = 0;
        bool ok = false;
        for(int i=d; i<=n; i++){
            mn = min(mn,pre[i-d]);
            if(pre[i]>=mn){ ok = true; break; }
        }
        if(ok) l = mid;
        else r = mid;
    }
    return l;
}
