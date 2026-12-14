#include<bits/stdc++.h>

using namespace std;
using ll = long long;

string s[5];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for(int i=0; i<5; i++) cin>>s[i];

    int mx = 0;
    for(int i=0; i<5; i++){
        int cur = 0;
        for(int j=0; j<5; j++){
            if(s[i][j] == 'o') cur++;
        }
        if(cur > mx) mx = cur;
    }

    for(int i=0; i<5; i++){
        int cur = 0;
        for(int j=0; j<5; j++){
            if(s[j][i] == 'o') cur++;
        }
        if(cur > mx) mx = cur;
    }

    int dw = 0;
    for(int i=0; i<5; i++){
        if(s[i][i] == 'o') dw++;
    }
    if(dw > mx) mx = dw;

    int up = 0;
    for(int i=0; i<5; i++){
        if(s[i][4-i] == 'o') up++;
    }
    if(up > mx) mx = up;

    int ans = 5 - mx;

    cout<<ans<<endl;

    return 0;
}
