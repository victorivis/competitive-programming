// https://codeforces.com/contest/2293/problem/D

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

#define int long long
#define ld long double
#define pb push_back
#define eb emplace_back
#define is insert
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define unique(x) (x).erase(unique((x).begin(), (x).end()), (x).end())
#define f(i,b,e) for (int i = (b); i < (e); ++i)
#define rf(i,b,e) for (int i = (b); i >= (e); --i)
#define fa(i,a) for (auto& i : (a))
#define sz(x) ((int)(x).size())
#define fi first
#define se second
#define mkp make_pair
#define mark if(info)
#define fit(x) for(auto it=(x).begin(); it!=(x).end(); it++)
#define show(x) (x==oo ? -1 : x)

using namespace std;
using namespace __gnu_pbds;

using par = array<int,2>;
using ii = pair<int,int>;
using iii = array<int,3>;

using vi = vector<int>;
using vii = vector<ii>;
using vvi = vector<vector<int>>;
using si = set<int>;
using mii = map<int,int>;

bool info = true;

template<class T1,class T2>ostream& operator<<(ostream& out,const pair<T1,T2>& v){
    return out<<'('<<v.fi<<","<<v.se<<')';
}
template<class C>auto operator<<(ostream& out,const C& v)->decltype(
    v.begin(),v.end(),
    typename enable_if<!is_convertible<C,string>::value>::type(),out){

    out<<"[ ";
    for(const auto& y:v)
        out<<y<<" ";
    return out<<"]";
}
template<class T,class... A>void _dbg(const char* s,const T& x,const A&... r){
    int b=0;
    while(*s&&(*s!=','||b)){
        b+=(*s=='('||*s=='['||*s=='{')-(*s==')'||*s==']'||*s=='}');
        cerr<<*s++;
    }
    cerr<<"="<<x;
    if constexpr(sizeof...(r)){
        cerr<<" ";_dbg(s+1+(s[1]==' '),r...);
    }else cerr<<"\n";
}
#define dbg(...) {_dbg(#__VA_ARGS__,__VA_ARGS__);}

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

bool all_test = 1;

const int MAXN = 1e6 + 1, MOD = 998244353, MODW = 998244353, oo = 1ll << 60;

const ld pi = acos(-1.0);
int fat[MAXN];

void init(){
    fat[0] = 1;
    f(i,1,MAXN){
        fat[i] = fat[i-1] * i % MOD;
    }
}

int bin(int a, int b, int m){
    int res=1;
    while(b){
        if(b&1) res = res*a%m;
        a = a*a%m;
        b>>=1;
    }
    return res;
}

int inv(int num){
    return bin(num, MOD-2, MOD);
}

int arranjo(int n, int k){
    return fat[n] * inv(fat[k]) % MOD;
}

int perm(int n, int k){
    assert(k<=n);
    return fat[n] * inv(fat[n-k]*fat[k]%MOD) % MOD;
}

int func(int qt, int cur, int tudo){
    int val_ele = cur-qt;
    int val_outro = (tudo-cur)-(qt-1);
    if(val_ele<0 or val_outro<0) return 0;

    int v1 = fat[qt] * perm(cur,qt) % MOD;
    int v2 = fat[qt-1] * perm(tudo-cur,qt-1) % MOD;
    int ans = v1*v2%MOD*qt%MOD;

    
    int p_ele = arranjo(val_ele+qt-1, qt-1);
    int p_outro = arranjo(val_outro+qt,qt);
    return ans*p_ele%MOD*p_outro%MOD;
}

void solve() {
    int n; cin >> n;
    mii d;

    f(i,0,n){
        int x; cin >> x;
        d[x]++;
    }

    int ans=0;
    fa(x,d){
        f(i,1,x.se+1){
            int y = func(i,x.se,n);
            ans += y;
            ans %= MOD;
        }
    }
    cout << ans << "\n";
}

signed main() {
    init();

    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int tc = 1;
    if (all_test) cin >> tc;
    while (tc--) solve();
    return 0;
}