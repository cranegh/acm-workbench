#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const ll MOD = 100000000-3;
const int N = 200005;

int n;
int a[N], b[N];

bool check(int a[], int b[]){
    int cnt = 0;
    int i=1, j = 1;
    int pre = 0;

    bool pp = true;
    for(; i<=n && j<=n; ){
        if(a[i] == b[j]) i++,j++;
        else
        if(a[i] != b[j]){
            cnt++;
            if(cnt == 1){
                pre = a[i];
                i++;
            }
            else if(cnt == 2){
                if(pre != b[j]){
                    pp = false;
                    break;
                }
                j++;
            }else if(cnt > 2){
                pp = false;
                break;
            }

        }
    }
    // cerr<<pre<<" "<<cnt<<'\n';

    if(cnt == 1){
        pp = false;
        if(j <= n && pre == b[j]) pp = true;
    }


    return pp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1; i<=n; i++) cin>>a[i];
    for(int i=1; i<=n; i++) cin>>b[i];

    cerr<<check(b,a);
    bool pp = false;
    if(check(a,b) || check(b,a)) pp = true;

    if(pp) cout<<"Yes\n";
    else cout<<"No\n";


    return 0;
}