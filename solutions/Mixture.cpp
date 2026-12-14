#include<bits/stdc++.h>

using namespace std;
using ll = long long;

void solve(){
    int n; cin>>n;
    string s; cin>>s;

    int m = 1<<n;
    vector<bool> safe(m);
    vector<bool> dp(m);

    for(int i=0; i<s.length(); i++){
        int x = i+1;
        if(s[i] == '0') safe[x] = true;
        else safe[x] = false;
    }

    dp[0] = true;
    for(int mask=1; mask<m; mask++){
        if(!safe[mask]) continue;

        for(int j=0; j<n; j++){
            if(mask&(1<<j)){
                int pre = mask^(1<<j);
                if(dp[pre]) dp[mask] = true;
            }
        }
    }

    string ans = "Yes";
    if(!dp[m-1]) ans = "No";

    cout<<ans<<'\n';
}

int main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}

