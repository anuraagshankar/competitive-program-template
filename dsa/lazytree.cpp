#include <map>
#include <iomanip>
#include <set>
#include <unordered_set>
#include <list>
#include <cmath>
#include <ctime>
#include <deque>
#include <queue>
#include <stack>
#include <string>
#include <bitset>
#include <cstdio>
#include <limits>
#include <vector>
#include <climits>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <numeric>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <unordered_map>
using namespace std;
typedef long long int ll;
typedef unsigned long long int ull;
typedef long double ld;
typedef set<ll>::iterator si;
typedef set<ll>::reverse_iterator rsi;
typedef unordered_set<ll>::iterator usi;
typedef map<ll,ll>::iterator mi;
typedef map<ll,ll>::reverse_iterator rmi;
typedef unordered_map<ll,ll>::iterator umi;
typedef pair<ll,ll> pll;
typedef map<ll,ll> mll;
typedef vector<ll> vll;
typedef vector<pll> vpll;
typedef vector<vll> vvll;
typedef vector<bool> vb;
#define M1 1000000007
#define M2 998244353
#define INF (1e9+7)
#define fast_io ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define vinput(x,n) for(ll ix=0;ix<n;ix++) cin>>x[ix];
#define vprint(x,a,n) for(ll ix=a;ix<a+n;ix++) cout<<x[ix]<<' ';cout<<'\n';
#define mprint(x,r,c) for(ll ix=0;ix<r;ix++){for(ll jdx=0;jdx<c;jdx++)cout<<x[ix][jdx]<<' ';cout<<'\n';}
#define print(x) cout<<x<<'\n'
#define printc(ix,x) cout<<"Case #"<<ix<<": "<<x<<endl
#define yes print("YES")
#define no print("NO")
#define all(x) x.begin(),x.end()
#define FOR(i,st,n) for(ll i = st; i < n; i++)
#define FORR(i,n,en) for(ll i = n-1; i >= en; i--)
#define F first
#define S second
#define mp make_pair

ll min(ll &x, ll &y) { return (x<y)?x:y; }
ll max(ll &x, ll &y) { return (x>y)?x:y; }

ll add(const ll &x, const ll &y, const ll &m) { return ((x%m + y%m)%m + m)%m; }
ll sub(const ll &x, const ll &y, const ll &m) { return ((x%m - y%m)%m + m)%m; }
ll mul(const ll &x, const ll &y, const ll &m) { return ((x%m * y%m)%m + m)%m; }

ll gcdExtended(ll a, ll b, ll *x, ll *y) 
{
    if (a == 0) 
    { 
        *x = 0, *y = 1; 
        return b; 
    } 
  
    ll x1, y1;
    ll gcd = gcdExtended(b%a, a, &x1, &y1); 
    *x = y1 - (b/a) * x1; 
    *y = x1; 
  
    return gcd; 
}
ll modInverse(ll b, ll m) 
{ 
    ll x, y;
    ll g = gcdExtended(b, m, &x, &y); 
    if (g != 1) 
        return -1;
    return (x%m + m) % m; 
}
ll modDivide(ll a, ll b, ll m) 
{ 
    a = a % m; 
    ll inv = modInverse(b, m);
    return (inv * a) % m; 
}
bool isPrime(ll x)
{
    for(ll i = 2; i <= sqrt(x); i++)
    {
        if(x%i == 0) return false;
    }
    return true;
}
bool sortbysec(const pair<ll,ll> &a, const pair<ll,ll> &b)
{ 
    return (a.second < b.second); 
} 
int sign(ll x)
{
    if(x < 0) return -1;
    else if(x > 0) return 1;
    else return 0;
}
vll prefix(const vll &a)
{
    ll n = a.size();
    vll res(n,0);
    res[0] = a[0];
    for(ll i = 1; i < n; i++) res[i] = res[i-1] + a[i];
    return res;
}

class lazyTree {
    vll data;
    vll lazy;
    ll n;
    ll calcSize(ll n);
    bool isLeaf(ll idx);
    ll rangeSum(ll low, ll high, ll st, ll en, ll i);
    void update(ll low, ll high, ll st, ll en, ll i, ll val);
public:
    lazyTree(vll x);
    ll rangeQuery(ll low, ll high);
    void rangeUpdate(ll low, ll high, ll val);
};

ll lazyTree::calcSize(ll n) {
    ll i = 1;
    while(i < n) i *= 2;
    return 2*i;
}

lazyTree::lazyTree(vll x) {
    n = calcSize(x.size());
    data = vll(n,0);
    lazy = vll(n,-1);
    for(ll i = n/2, j = 0; j < x.size(); i++, j++) data[i] = x[j];
    FORR(i,n/2,1) data[i] = data[2*i]+data[2*i+1];
}

ll lazyTree::rangeQuery(ll low, ll high) {
    return rangeSum(low, high, 1, n/2, 1);
}

bool lazyTree::isLeaf(ll idx) {
    return (idx*2 >= n);
}

ll lazyTree::rangeSum(ll low, ll high, ll st, ll en, ll i) {
    // low, high - given query limits
    // st, en - node range
    // i - node index
    if(lazy[i] != -1) {
        ll len = en-st+1;
        data[i] = len*lazy[i];
        if(!isLeaf(i)) lazy[2*i] = lazy[2*i+1] = lazy[i];
        lazy[i] = -1;
    }

    if(st >= low && en <= high) {
        // full overlap
        return data[i];
    }
    else if(en < low || st > high) {
        // no overlap
        return 0;
    }

    ll mid = (st+en)/2;
    // data[i] = rangeSum(low,high,st,mid,2*i) + rangeSum(low,high,mid+1,en,2*i+1);
    // return data[i];
    return rangeSum(low,high,st,mid,2*i) + rangeSum(low,high,mid+1,en,2*i+1);
}

void lazyTree::rangeUpdate(ll low, ll high, ll val) {
    update(low, high, 1, n/2, 1, val);
}

void lazyTree::update(ll low, ll high, ll st, ll en, ll i, ll val) {
    ll len = en-st+1;
    if(lazy[i] != -1) {
        data[i] = len*lazy[i];
        if(!isLeaf(i)) lazy[2*i] = lazy[2*i+1] = lazy[i];
        lazy[i] = -1;
    }

    if(st >= low && en <= high) {
        data[i] = len*val;
        if(!isLeaf(i)) lazy[2*i] = lazy[2*i+1] = val;
        return;
    }
    else if(en < low || st > high) {
        return;
    }
    ll mid = (st+en)/2;
    update(low,high,st,mid,2*i,val);
    update(low,high,mid+1,en,2*i+1,val);
    data[i] = data[2*i]+data[2*i+1];
}

int main()
{
	fast_io;
    #ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    #endif
    ll t = 1;
    cin >> t;
    ll cs = 0;
    while(t--)
    {
        cs++;
        ll n, m;
        cin >> n >> m;
        string s, f;
        cin >> s >> f;
        vpll q(m);
        FOR(i,0,m) cin >> q[i].F >> q[i].S;
        vll a(n), b(n);
        FOR(i,0,n) {
            a[i] = s[i]-'0';
            b[i] = f[i]-'0';
        }
        lazyTree lz(b);
        bool flag = true;
        FORR(i,m,0) {
            ll l = q[i].F, r = q[i].S;
            ll len = r-l+1;
            ll sum = lz.rangeQuery(l,r);
            if(2*sum == len) {
                flag = false;
                break;
            }
            else if(2*sum < len) lz.rangeUpdate(l,r,0);
            else lz.rangeUpdate(l,r,1);
        }
        // FOR(i,1,n+1) cout << lz.rangeQuery(i,i) << ' ';
        // cout << '\n';
        FOR(i,1,n+1) {
            if(lz.rangeQuery(i,i) != a[i-1]) {
                flag = false;
                break;
            }
        }
        if(flag) yes;
        else no;
    }
    return 0;
}