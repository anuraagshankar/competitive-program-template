#include <map>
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
#define M1 998244353
#define M2 1000000007
#define fast_io ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define vinput(x,n) for(lli i=0;i<n;i++) cin>>x[i];
#define vprint(x,a,n) for(lli i=a;i<a+n;i++) cout<<x[i]<<' ';cout<<'\n';
#define print(x) cout<<x<<'\n';
#define range(x) x.begin(),x.end()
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

void solve(mll &a, lli n)
{
    vector<vll> ncr(n+1), cncr(n+1);
    for(mi it = a.begin(); it != a.end(); it++)
    {
        lli i = it->first, k = it->second;
        ncr[i] = vll(k+1);
        cncr[i] = vll(k+1);
        ncr[i][0] = 1;
        cncr[i][0] = 1;
        for(lli j = 1; j <= k; j++)
        {
            ncr[i][j] = (ncr[i][j-1]*(k-j+1)) % M2;
            ncr[i][j] = modDivide(ncr[i][j], j, M2);
            cncr[i][j] = (cncr[i][j-1] + ncr[i][j]) % M2;
        }
    }
    
    vll res(n+1,0);
    for(mi it = a.begin(); it != a.end(); it++)
    {
        for(lli i = 1; i <= it->second; i++)
        {
            lli total = ncr[it->first][i];
            mi jt;
            for(jt = a.begin(); jt != it; jt++) total = total*cncr[jt->first][min(jt->second, i-1)]%M2;
            jt++;
            for(;jt != a.end(); jt++) total = total*cncr[jt->first][min(jt->second, i)]%M2;
            res[it->first] = (res[it->first]+total)%M2;
        }
    }

    vprint(res,1,n);
}

int main()
{
	fast_io;
    #ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    #endif
    lli t;
    cin >> t;
    while(t--)
    {
        lli n;
        cin >> n;
        mll a;
        for(lli i = 0; i < n; i++)
        {
            lli x;
            cin >> x;
            a[x]++;
        }
        solve(a,n);
    }
    return 0;
}