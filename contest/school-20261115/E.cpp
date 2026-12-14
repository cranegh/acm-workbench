#include<bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;

const int N = 200005;

int n,d;
ld a[N], pre[N];

bool check(ld x){
    for(int i=1; i<=n; i++) pre[i] = pre[i-1] + a[i] - x;

    ld mn = 0;
    for(int i=d; i<=n; i++){
        mn = min(pre[i-d],mn);

        if(pre[i] - mn >= 0) return true;
    }

    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>d;
    for(int i=1; i<=n; i++) cin>>a[i];


    ld l = 0, r = 100;
    for(int i=0; i<80; i++){
        ld mid = (l+r)/2;
        
        if(check(mid)) l = mid;
        else r = mid;
    }

    cout<<fixed<<setprecision(10)<<(l+r)/2;

    return 0;

}