#include<bits/stdc++.h>

using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;
    double ans = 0;
    for(int i=1; i<=n; i++) ans += 1.0/n;

    cout<<ans<<endl;

    return 0;
}