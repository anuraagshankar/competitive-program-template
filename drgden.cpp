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
#include <chrono>
#include <random>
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
#define INF 1e18
#define fast_io ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define vinput(x,n) for(ll ix=0;ix<n;ix++) cin>>x[ix];
#define vprint(x,a,n) for(ll ix=a;ix<a+n;ix++) cout<<x[ix]<<' ';cout<<'\n';
#define mprint(x,r,c) for(ll ix=0;ix<r;ix++){for(ll jdx=0;jdx<c;jdx++)cout<<x[ix][jdx]<<' ';cout<<'\n';}
#define print(x) cout<<x<<'\n'
#define printc(ix,x) cout<<"Case #"<<ix<<": "<<x<<endl
#define yes print("YES")
#define no print("NO")
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define FOR(i,st,n) for(ll i = st; i < n; i++)
#define FORR(i,n,en) for(ll i = n-1; i >= en; i--)
#define F first
#define S second
#define mp make_pair
#define pb push_back
// mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

ll min(ll &x, ll &y) { return (x<y)?x:y; }
ll max(ll &x, ll &y) { return (x>y)?x:y; }

ll add(const ll &x, const ll &y, const ll &m) { return ((x%m + y%m)%m + m)%m; }
ll sub(const ll &x, const ll &y, const ll &m) { return ((x%m - y%m)%m + m)%m; }
ll mul(const ll &x, const ll &y, const ll &m) { return ((x%m * y%m)%m + m)%m; }

ll nc2(const ll &x) { return x*(x-1)/2; }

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
bool isSquare(ll x) {
    ll y = sqrt(x);
    return y*y == x;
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
    if(n == 0) return {};
    vll res(n,0);
    res[0] = a[0];
    for(ll i = 1; i < n; i++) res[i] = res[i-1] + a[i];
    return res;
}
vll suffix(const vll &a) {
    ll n = a.size();
    vll res(n,0);
    res[n-1] = a[n-1];
    FORR(i,n-1,0) res[i] = res[i+1]+a[i];
    return res;
}
vll primesTillN(ll n) 
{
    vb prime(n+1,true);
    for(ll p=2; p*p<=n; p++) {
        if(prime[p] == true) {
            for(ll i=p*p; i<=n; i += p) prime[i] = false; 
        } 
    } 

    vll res;
    for(ll i = 2; i <= n; i++) if(prime[i]) res.push_back(i);
    return res;
}
ll MAXN = 1000005;
ll spf[1000005];
void sieve()
{
    spf[1] = 1;
    for (ll i=2; i<MAXN; i++)
        spf[i] = i;
 
    for (ll i=4; i<MAXN; i+=2)
        spf[i] = 2;
 
    for (ll i=3; i*i<MAXN; i++)
    {
        if (spf[i] == i)
        {
            for (ll j=i*i; j<MAXN; j+=i)
                if (spf[j]==j)
                    spf[j] = i;
        }
    }
}

mll getFactorization(ll x)
{
    mll ret;
    while (x != 1)
    {
        ret[spf[x]]++;
        x = x / spf[x];
    }
    return ret;
}

int main()
{
	fast_io;
    #ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    #endif
    ll t = 1;
    sieve();
    cin >> t;
    ll cs = 0;
    while(t--)
    {
        cs++;
        ll n;
        cin >> n;
        vll a(n);
        vinput(a,n);
        mll m;
        FOR(i,0,n) {
            mll mm = getFactorization(a[i]);
            ll x = 1;
            for(pll p : mm) {
                if(p.S%2) x *= p.F;
            }
            m[x]++;
        }
        ll c1 = 0, c2 = m[1];
        for(pll p : m) {
            c1 = max(c1,p.S);
            if(p.S%2 == 0 && p.F != 1) c2 += p.S;
        }
        c2 = max(c1,c2);
        ll q;
        cin >> q;
        FOR(i,0,q) {
            ll x;
            cin >> x;
            if(x == 0) print(c1);
            else print(c2);
        }
        
    }
    return 0;
}