#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll maximum_beauty(const vector<ll>& a,int k,ll x) {
    const ll NEG=-(1LL<<60);
    vector<ll>power(k+1,1);
    for(int h=1;h<=k;h++)power[h]=power[h-1]*x;

    vector<vector<ll>>f(k+1,vector<ll>(k+1,NEG));
    vector<vector<ll>>g=f,nf=f;
    f[0][0]=0;
    ll res=0;

    for(ll value:a){
        // Allow a new answer subarray to begin at this element.
        f[0][0]=max(f[0][0],0LL);

        // End any subset of the old active intervals.
        for(int t=0;t<=k;t++){
            for(int h=t;h>=0;h--){
                g[t][h]=f[t][h];
                if(h<t)g[t][h]=max(g[t][h],g[t][h+1]);
            }
        }

        // Start new intervals, then add the current element exactly once.
        // g holds scores before adding this element; nf holds new scores.
        for(int t=0;t<=k;t++){
            for(int h=0;h<=t;h++){
                if(h>0)g[t][h]=max(g[t][h],g[t-1][h-1]);
                nf[t][h]=NEG;
                if(g[t][h]==NEG)continue;
                nf[t][h]=g[t][h]+value*power[h];
                res=max(res,nf[t][h]);
            }
        }
        f.swap(nf);
    }

    return res;
}

#ifndef QUESTIONS_NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;
    while(T--){
        int n,k;
        ll x;
        cin>>n>>k>>x;
        vector<ll>a(n);
        for(auto &value:a)cin>>value;
        cout<<maximum_beauty(a,k,x)<<'\n';
    }
    return 0;
}
#endif
