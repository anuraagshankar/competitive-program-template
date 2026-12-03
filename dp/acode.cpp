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
bool isPrime(lli x)
{
    for(lli i = 2; i <= sqrt(x); i++)
    {
        if(x%i == 0) return false;
    }
    return true;
}

lli acode(const vll &a, lli i, lli n)
{
    if(i == n) return 1;
    if(i > n) return 0;

    lli v1 = acode(a,i+1,n);
    lli v2 = 0;
    if(i+1 < n)
    {
        lli x = 10*a[i]+a[i+1];
        if(x <= 26) v2 = acode(a,i+2,n);
    }
    return v1+v2;
}

lli acode(const vll &a, lli n)
{
    vll dp(n+1,0);
    dp[0] = dp[1] = 1;
    for(lli i = 2; i <= n; i++)
    {
        lli x = a[i-2]*10 + a[i-1];
        if(x >= 10 && x <= 26) dp[i] = dp[i-2];
        if(a[i-1]) dp[i] += dp[i-1];
    }
    return dp[n];
}

int main()
{
	fast_io;
    /*#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    #endif*/
    lli t = 1;
    // cin >> t;
    lli cs = 0;
    while(t)
    {
        string s;
        cin >> s;
        if(s == "0") break;
        lli n = s.length();
        vll a(n,0);
        for(lli i = 0; i < n; i++) a[i] = s[i]-'0';
        print(acode(a,n));
    }
    return 0;
}