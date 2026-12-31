// https://codeforces.com/contest/2258/problem/C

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
    return;
    int b=0;
    while(*s&&(*s!=','||b)){
        b+=(*s=='('||*s=='['||*s=='{')-(*s==')'||*s==']'||*s=='}');
        cout<<*s++;
    }
    cout<<"="<<x;
    if constexpr(sizeof...(r)){
        cout<<" ";_dbg(s+1+(s[1]==' '),r...);
    }else cout<<"\n";
}
#define dbg(...) {_dbg(#__VA_ARGS__,__VA_ARGS__);}

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

bool all_test = 1;

const int MAXN = 2e5 + 1, MOD = 1e9 + 7, MODW = 998244353, oo = 1ll << 60;

const ld pi = acos(-1.0);

void solve() {
    int n; cin >> n;
    
    int p1=1;
    int cont=2;
    vi dist1(n+1,-1);
    dist1[p1]=0;

    f(i,1,n+1){
        if(i==p1) continue;

        while(true){
            cout << "? " << p1 << " " << i << " " << cont << endl;
            int x; cin >> x;

            if(x==1){
                cont++;
            }
            else{
                dist1[i] = cont-1;
                break;
            }
        }
    }
    int p2 = max_element(all(dist1))-dist1.begin();

    int vp2 = cont-1;
    vi dist2(n+1,-1);
    dist2[p2] = 0;
    dist2[p1] = cont-1;

    f(i,1,n+1){
        if(i==p1 or i==p2) continue;

        while(true){
            cout << "? " << p2 << " " << i << " " << cont << endl;
            int x; cin >> x;

            if(x==1){
                cont++;
            }
            else{
                dist2[i] = cont-1;
                break;
            }
        }
    }

    int mx = *max_element(all(dist2));
    if(mx==vp2){
        cout << "! " << p1 << " " << p2 << " " << mx << endl;

    }
    else if(mx>vp2){
        int p3 = max_element(all(dist2))-dist2.begin();
        cout << "! " << p2 << " " << p3 << " " << mx << endl;
    }
    else assert(false);
}

signed main() {
    int tc = 1;
    if (all_test) cin >> tc;
    while (tc--) solve();
    return 0;
}