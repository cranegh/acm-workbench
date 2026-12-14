#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 500005;

int pre[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;
    string s; cin>>s;

    int m = 0;
    for(int i=0; i<n; i++)
        if(s[i] == '1') m++;

    for(int i=0; i<n; i++)
        pre[i+1] = pre[i] + (s[i] == '0');

    int ans = m;
    for(int i=1; i+m-1<=n; i++){
        int j = i+m-1;

        int cur = pre[j] - pre[i-1];
        if(ans > cur) ans = cur;
    }

    cout<<ans<<endl;
    
    return 0;
    
}