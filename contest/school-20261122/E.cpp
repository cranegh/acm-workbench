#include<bits/stdc++.h>

using namespace std;
using ll = long long;

int T,Q; 
void solve(){
    if(Q == 1){
        int h,m; char ch;
        cin>>h>>ch>>m;
        char H = h + 'A';
        char M = m%26 + 'A';
        int cnt = m/26;
    
        string ans = "";
        if(cnt == 0){
            ans += "0";
            ans += H;
            ans += M;
        }else if(cnt == 1){
            ans += H;
            ans += "0";
            ans += M;
        }else if(cnt == 2){
            ans += H;
            ans += M;
            ans += "0";
        }

        cout<<ans<<endl;
    }else if(Q == 2){
        string s; cin>>s;
        if(s[0] == '0'){
            char H = s[1];
            char M = s[2];

            int h = H - 'A';
            int m = M - 'A';
            printf("%02d:%02d",h,m);
            cout<<endl;
            
        }else if(s[1] == '0'){
            char H = s[0];
            char M = s[2];
            
            int h = H - 'A';
            int m = M - 'A';
            m += 26;
            printf("%02d:%02d",h,m);
            cout<<endl;
        }else if(s[2] == '0'){
            char H = s[0];
            char M = s[1];
            
            int h = H - 'A';
            int m = M - 'A';
            m += 52;
            printf("%02d:%02d",h,m);
            cout<<endl;

        }


    }
}

int main(){
    cin>>T>>Q;

    while(T--) solve();

    return 0;

}