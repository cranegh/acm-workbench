#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 100005;
ll a[N], pre[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,k; cin>>n>>k;
    for(int i=1; i<=n; i++) cin>>a[i];
    for(int i=1; i<=n; i++) pre[i] = pre[i-1] + a[i];

    cout<<fixed<<setprecision(6);
    for(int i=k; i<=n; i++){
        double cur = 1.0*(pre[i] - pre[i-k])/k;
 
        if(cur >= 1024){
            double c = cur/1024;
            cout<<c<<" MiBps\n";
        }else{
            cout<<cur<<" KiBps\n";
        }
    }


    return 0;
}