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
typedef long long int lli;
typedef long double ld;
typedef set<lli>::iterator si;
typedef set<lli>::reverse_iterator rsi;
typedef unordered_set<lli>::iterator usi;
typedef map<lli,lli>::iterator mi;
typedef map<lli,lli>::reverse_iterator rmi;
typedef unordered_map<lli,lli>::iterator umi;
typedef pair<lli,lli> pll;
typedef map<lli,lli> mll;
typedef vector<lli> vll;
typedef vector<pll> vpll;
typedef vector<vll> vvll;
#define M1 1000000007
#define M2 998244353
#define INF (1e9+7)
#define fast_io ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define vinput(x,n) for(lli idx=0;idx<n;idx++) cin>>x[idx];
#define vprint(x,a,n) for(lli idx=a;idx<a+n;idx++) cout<<x[idx]<<' ';cout<<'\n';
#define mprint(x,r,c) for(lli idx=0;idx<r;idx++){for(lli jdx=0;jdx<c;jdx++)cout<<x[idx][jdx]<<' ';cout<<'\n';}
#define print(x) cout<<x<<'\n'
#define printc(idx,x) cout<<"Case #"<<idx<<": "<<x<<endl
#define yes print("YES")
#define no print("NO")
#define all(x) x.begin(),x.end()
#define FOR(i,n) for(lli i = 0; i < n; i++)

lli min(lli &x, lli &y) { return (x<y)?x:y; }
lli max(lli &x, lli &y) { return (x>y)?x:y; }
 
lli gcdExtended(lli a, lli b, lli *x, lli *y) 
{
    if (a == 0) 
    { 
        *x = 0, *y = 1; 
        return b; 
    } 
  
    lli x1, y1;
    lli gcd = gcdExtended(b%a, a, &x1, &y1); 
    *x = y1 - (b/a) * x1; 
    *y = x1; 
  
    return gcd; 
}
lli modInverse(lli b, lli m) 
{ 
    lli x, y;
    lli g = gcdExtended(b, m, &x, &y); 
    if (g != 1) 
        return -1;
    return (x%m + m) % m; 
}
lli modDivide(lli a, lli b, lli m) 
{ 
    a = a % m; 
    lli inv = modInverse(b, m);
    return (inv * a) % m; 
}
bool isPrime(lli x)
{
    for(lli i = 2; i <= sqrt(x); i++)
    {
        if(x%i == 0) return false;
    }
    return true;
}

// x = source
vll dijsktra(const vector<vpll> &g, lli n, lli x)
{
    set<pll> adj;
    adj.insert({0,x});
    vll d(n+1,INF);
    d[x] = 0;
    while(!adj.empty())
    {
        lli v = adj.begin()->second;
        adj.erase(adj.begin());
        FOR(i,g[v].size())
        {
            lli u = g[v][i].first, w = g[v][i].second;
            if(d[u] > d[v]+w)
            {
                if(d[u] != INF) adj.erase({d[u],u});

                d[u] = d[v] + w;
                adj.insert({d[u],u});
            }
        }
    }
    return d;
}

int main()
{
	fast_io;
    #ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    #endif
    lli t = 1;
    // cin >> t;
    lli cs = 0;
    while(t--)
    {
        lli n, m;
        cin >> n >> m;
        lli x;
        cin >> x;
        vector<vpll> g(n+1);
        FOR(i,m)
        {
            lli x, y, w;
            cin >> x >> y >> w;
            g[x].push_back({y,w});
            g[y].push_back({x,w});
        }
    }
    return 0;
}
