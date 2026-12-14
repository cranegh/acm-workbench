#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
char st[N];

void solve(){
    int n; cin>>n;
    string s; cin>>s;

    int idx = 0;
    for(int i=0; i<n; i++){
        char ch = s[i];

        st[idx] = ch;
        if(idx >= 2){
            bool p1 = st[idx-2] == 'N' && st[idx-1] == 'T' && st[idx] == 'T';
            bool p2 = st[idx-2] == 'F' && st[idx-1] == 'F' && st[idx] == 'T';
            if(p1 || p2) idx -= 3;
        }

        idx++;
    }

    cout<<idx<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}