// 组合数
// 阶乘与快速幂逆元求组合数；预处理 O(n)，查询 O(log MOD)
// 先 init(最大 n)，0<=n<N 且 n<MOD；保留原 inv 快速幂和单次求逆
#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 1e7+9;
const int MOD = 1e9+7;
ll f[N];

ll qpow(ll a , ll n){
    ll res=1;
    while(n>0){
        if(n%2==1) res=res*a%MOD;
        a=a*a%MOD;
        n/=2;
    }
    return res;
}

ll inv(ll x){
    return qpow(x,MOD-2);
}

void init(int n){
    f[0]=1;
    for(int i=1 ; i<=n ; i++) f[i]=i*f[i-1]%MOD;
}

ll c(ll n , ll m){
    if(m<0 || m>n) return 0;
    return f[n]*inv(f[m])%MOD*inv(f[n-m])%MOD;
}


// up 次 +1、down 次 -1，从 0 出发且每个前缀和非负的排列数（模 MOD）。
// up,down>=0，先 init(最大 up+down)，总步数小于 N 和 MOD，可复用阶乘表。
// 把首次到达 -1 之前（含该步）的步子反向，非法走法对应 down-1 次下降。
// init(6); ballot(3,2) 为 5；ballot(k,k) 为第 k 个 Catalan 数。
ll ballot(int up, int down){
    if(down>up) return 0;
    int total = up+down;
    return (c(total,down)-c(total,down-1)+MOD)%MOD;
}
