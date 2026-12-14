#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
ll p[N];
int n; 

void solve(){
    cin>>n;
    for(int i=1; i<=n; i++) cin>>p[i];

    vector<int> tail;

    for(int i=1; i<=n; i++){
        int x = p[i];
        auto it = lower_bound(tail.begin(),tail.end(),x);

        if(it == tail.end()) tail.push_back(x);
        else *it = x;
    }

    cout<<n-tail.size()<<'\n';

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}