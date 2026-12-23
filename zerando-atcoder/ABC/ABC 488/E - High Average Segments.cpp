// https://atcoder.jp/contests/abc488/tasks/abc488_e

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

bool all_test = 0;

const int MAXN = 2e5 + 1, MOD = 1e9 + 7, MODW = 998244353, oo = 1ll << 60;

const ld pi = acos(-1.0);

struct fenwick{
    int n;
    vi a;
    fenwick(int tam){
        n = tam+1;
        a.assign(n,0);
    }

    void update(int i, int x){
        for(;i<n;i+=i&-i){
            a[i]+=x;
        }
    }

    int query(int i){
        int acc=0;
        for(;i>0;i-=i&-i){
            acc += a[i];
        }
        return acc;
    }
};

void solve() {
    int n, k; cin >> n >> k;
    k = n*(n+1)/2-k+1;
    vi a(n);
    f(i,0,n) cin >> a[i];

    auto func = [&](int val){
        vector<__int128> pref(a.size()+1);
        vector<__int128> comp = {0};
        f(i,0,n){
            pref[i+1] = pref[i]+a[i]-val;
            comp.pb(pref[i+1]);
        }

        sort(all(comp));
        comp.resize(unique(all(comp))-comp.begin());
        fenwick st(n+6);

        int acc=0;
        rf(i,n,0){
            int cur = lower_bound(all(comp),pref[i])-comp.begin()+2;
            int maiores = st.query(n+4)-st.query(cur-1);

            acc+=maiores;
            st.update(cur,1);
        }

        assert(acc<=n*(n+1)/2);
        return acc;
    };
    
    int l=1,r=accumulate(all(a),0ll)+1;
    int ans=-1;

    while(l<=r){
        int m = l+r>>1;
        int val = func(m);
        if(val>=k){
            l = m+1;
            ans = m;
        }
        else{
            r = m-1;
        }
    }
    assert(ans!=-1);
    cout << ans << "\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int tc = 1;
    if (all_test) cin >> tc;
    while (tc--) solve();
    return 0;
}