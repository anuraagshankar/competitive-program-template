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
#define M1 1000000007
#define M2 998244353
#define fast_io ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define vinput(x,n) for(ll idx=0;idx<n;idx++) cin>>x[idx];
#define vprint(x,a,n) for(ll idx=a;idx<a+n;idx++) cout<<x[idx]<<' ';cout<<'\n';
#define mprint(x,r,c) for(ll idx=0;idx<r;idx++){for(ll jdx=0;jdx<c;jdx++)cout<<x[idx][jdx]<<' ';cout<<'\n';}
#define print(x) cout<<x<<'\n'
#define printc(idx,x) cout<<"Case #"<<idx<<": "<<x<<endl
#define yes print("YES")
#define no print("NO")
#define range(x) x.begin(),x.end()
#define F first
#define S second
#define mp make_pair

ll min(ll &x, ll &y) { return (x<y)?x:y; }
ll max(ll &x, ll &y) { return (x>y)?x:y; }
 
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
    }
    return 0;
}