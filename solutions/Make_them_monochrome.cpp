#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 300005;
struct Node{
    int cnt;
    int x;
};

ll a[N];
Node tr[N<<2];

Node merge(Node l, Node r){
    Node res = {0,0};
    if(l.cnt == 2 || r.cnt == 2){
        res.cnt = 2;
    }else if(l.cnt == 1 && r.cnt == 1){
        if(l.x == r.x){
            res.cnt = 1;
            res.x = l.x;
        }else{
            res.cnt = 2;
        }
    }else if(l.cnt == 0 && r.cnt == 0){
        
    }else{
        res.cnt = 1;
        res.x = l.x+r.x;
    }

    return res;
}

void pushup(int u){
    tr[u] =  merge(tr[u<<1],tr[u<<1|1]);
}

void build(int u, int l, int r){
    if(l == r){
        if(a[l] > 0){
            tr[u].cnt = 1;
            tr[u].x = a[l];
        }else{
            tr[u].cnt = 0;
            tr[u].x = 0;
        }

        return;
    }

    int mid = (l+r)>>1;
    build(u<<1,l,mid);
    build(u<<1|1,mid+1,r);

    pushup(u);
}

void modify(int u, int l, int r, int pos, ll x){
    if(l == r){
        if(x > 0){
            tr[u].cnt = 1;
            tr[u].x = x;
        }else{
            tr[u].cnt = 0;
            tr[u].x = 0;
        }
        return;
        
    }else{
        int mid = (l+r)>>1;

        if(mid >= pos) modify(u<<1,l,mid,pos,x);
        else modify(u<<1|1,mid+1,r,pos,x);
    }

    pushup(u);
}

bool InRange(int l, int r, int ql, int qr){
    return (l >= ql) && (r <= qr);
}

Node query(int u, int l, int r, int ql, int qr){
    Node res = {0,0};
    if(InRange(l,r,ql,qr)) return tr[u];
    
    int mid = (l+r)>>1;
    if(mid >= ql) res = merge(res,query(u<<1,l,mid,ql,qr));
    if(mid < qr) res = merge(res,query(u<<1|1,mid+1,r,ql,qr));
    
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n,q; cin>>n>>q;
    for(int i=1; i<=n; i++) cin>>a[i];
    build(1,1,n);

    for(int i=0; i<q; i++){
        int op; cin>>op;
        if(op == 1){
            int i,x; cin>>i>>x;
            modify(1,1,n,i,x);
        }else if(op == 2){
            int ql, qr; cin>>ql>>qr;
            if(query(1,1,n,ql,qr).cnt <= 1) cout<<"Yes\n";
            else cout<<"No\n";
        }
    }

    return 0;
}