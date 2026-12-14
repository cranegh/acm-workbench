#include<iostream>
#include<algorithm>

using namespace std;

int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    int n,k; cin>>n>>k;
    string s; cin>>s;

    int cnt0 = 0, rcanget = 0;
    for(int i=0; i<n; i++){
        if(s[i] == '0'){
            cnt0++;
            if(cnt0 == k){
                rcanget++;
                cnt0 = 0;
            }
        }else{
            cnt0 = 0;
        }
    }

    int allk = n/k;
    int ansr = rcanget/2;
    int anst = allk - ansr;

    cout<<anst*k<<endl;
    
    return 0;
}