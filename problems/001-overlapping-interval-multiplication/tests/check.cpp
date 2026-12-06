#define QUESTIONS_NO_MAIN
#include "../solution.cpp"

ll ordinary_beauty(const vector<ll>& a) {
    ll current=0,res=0;
    for(ll value:a){
        current=max(0LL,current+value);
        res=max(res,current);
    }
    return res;
}

ll brute(const vector<ll>& a,int remaining,ll x) {
    ll res=ordinary_beauty(a);
    if(remaining==0)return res;
    int n=static_cast<int>(a.size());
    for(int l=0;l<n;l++){
        vector<ll>b=a;
        for(int r=l;r<n;r++){
            b[r]*=x;
            res=max(res,brute(b,remaining-1,x));
        }
    }
    return res;
}

void check(const vector<ll>& a,int k,ll x,ll expected) {
    ll actual=maximum_beauty(a,k,x);
    if(actual!=expected){
        cerr<<"Mismatch: n="<<a.size()<<" k="<<k<<" x="<<x<<'\n';
        for(ll value:a)cerr<<value<<' ';
        cerr<<"\nexpected="<<expected<<" actual="<<actual<<'\n';
        exit(1);
    }
}

int main() {
    struct Case { vector<ll>a; int k; ll x,expected; };
    vector<Case>regressions={
        {{-10,9,-8,9},2,-2,81},
        {{-3,8,-2,1,-6},1,-2,22},
        {{1,-2,3},2,-1,6},
        {{-3},2,-2,6},
        {{4,-100,7},1,0,11},
        {{5,-4,5},0,-3,6},
        {{5,-4,5},2,2,24},
        {{-5,-1,-2},3,1,0},
        {{4,-100,7,-100,9},2,0,20},
        {{0,0,0},4,-3,0}
    };
    for(const auto& c:regressions){
        check(c.a,c.k,c.x,c.expected);
        if(brute(c.a,c.k,c.x)!=c.expected){
            cerr<<"Regression expectation is incorrect\n";
            return 1;
        }
    }

    int exhaustive_count=0;
    for(int n=1;n<=4;n++){
        vector<ll>a(n);
        function<void(int)>enumerate=[&](int i){
            if(i==n){
                for(ll x:{-2LL,-1LL,0LL,1LL,2LL}){
                    for(int k=0;k<=3;k++){
                        check(a,k,x,brute(a,k,x));
                        exhaustive_count++;
                    }
                }
                return;
            }
            for(ll value:{-2LL,0LL,3LL}){
                a[i]=value;
                enumerate(i+1);
            }
        };
        enumerate(0);
    }

    mt19937 rng(20261206);
    const int random_count=200;
    for(int test=0;test<random_count;test++){
        int n=1+static_cast<int>(rng()%6);
        int k=static_cast<int>(rng()%5);
        ll x=static_cast<int>(rng()%7)-3;
        vector<ll>a(n);
        for(auto& value:a)value=static_cast<int>(rng()%19)-9;
        check(a,k,x,brute(a,k,x));
    }

    vector<ll>large(100000,10000);
    check(large,8,10,100000000000000000LL);
    fill(large.begin(),large.end(),-10000);
    check(large,8,-10,10000000000000000LL);

    cout<<"PASS: "<<regressions.size()<<" fixed regressions, "
        <<exhaustive_count<<" exhaustive cases, "<<random_count
        <<" seeded random cases, 2 large boundary cases.\n";
    return 0;
}
