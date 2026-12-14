#include<bits/stdc++.h>

using namespace std;
using ll = long long;

void solve(){
    int n; cin>>n;
    vector<int> p(n+1,0);
    int sum = 0;
    for(int i=1; i<=n; i++) sum += i;

    int pre = 0;
    for(int i=1; i<=n-2; i++){
        cout<<"? "<<n-i<<" ";
        for(int j=i+1; j<=n; j++) cout<<j<<" ";
        cout<<endl;
        
        int res; cin>>res;
        p[i] = sum - res - pre;
        pre +=  p[i];
    }

    cout<<"? "<<n-1<<" ";
    for(int i=1; i<=n-1; i++) cout<<i<<" ";
    cout<<endl;
    
    int res; cin>>res;
    p[n] = sum - res;

    p[n-1] = sum - p[n] - pre;

    cout<<"! ";
    for(int i=1; i<=n; i++) cout<<p[i]<<" ";
    cout<<endl;

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}
