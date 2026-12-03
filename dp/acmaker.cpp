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
/* RECURSIVE
lli ways(vector<string> phrase, string acr, lli i, lli j, lli low, lli high, lli c)
{
    lli n = acr.length();

    if(c==n && i==phrase.size()-1)
    {
        return 1;
    }
    if(low>high || i>=phrase.size())
    {
        return 0;
    }

    lli cnt = 0;
    for(lli idx = j; idx < phrase[i].length(); idx++)
    {
        if(phrase[i][idx] == acr[low])
        {
            cnt += ways(phrase,acr,i,idx+1,low+1,high,c+1);
            cnt += ways(phrase,acr,i+1,0,low+1,min(high+1,n-1),c+1);
        }
    }
    return cnt;
}
*/

lli ways(string s1, string s2)
{
    lli n = s1.length(), m = s2.length();
    
    if(m > n) return 0;
    
    vvll dp(n,vll(m,0));
    dp[0][0] = (s1[0] == s2[0]);
    for(lli i = 1; i < n; i++) dp[i][0] = dp[i-1][0] + (s1[i]==s2[0]);

    for(lli i = 1; i < n; i++)
    {
        for(lli j = 1; j < m; j++)
        {
            if(j > i) continue;
            else if(j == i) dp[i][j] = (dp[i-1][j-1] && s1[i]==s2[j]);
            else
            {
                dp[i][j] = dp[i-1][j];
                if(s1[i] == s2[j]) dp[i][j] += dp[i-1][j-1];
            }       
        }
    }
    return dp[n-1][m-1];
}

lli acmaker(const vector<string> &w, string acr)
{
    lli n = w.size(), m = acr.length();
    
    if(n > m) return 0;
    if(n == 1) return ways(w[0],acr);

    vvll dp(n,vll(m,0));
    vll low(n),high(n);
    for(lli i = 0; i < n; i++)
    {
        low[i] = i;
        high[i] = i+m-n;
    }

    for(lli i = 0; i <= high[0]; i++) dp[0][i] = ways(w[0],acr.substr(0,i+1));
  
    for(lli i = 1; i < n-1; i++)
    {
        for(lli j = low[i]; j <= high[i]; j++)
        {
            for(lli k = low[i]; k <= j; k++)
            {
                dp[i][j] += ways(w[i],acr.substr(k,j-k+1)) * dp[i-1][k-1];
                lli x = dp[i][j];
                x=1;
            }
        }
    }

    for(lli i = low[n-1]; i < m; i++)
    {
        dp[n-1][i] = ways(w[n-1],acr.substr(i,m-i)) * dp[n-2][i-1];
    }

    lli res = 0;
    for(lli i = 0; i < m; i++) res += dp[n-1][i];

    return res;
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
    while(t)
    {
        lli n;
        cin >> n;
        if(n == 0) break;
        unordered_set<string> inv;
        for(lli i = 0; i < n; i++)
        {
            string s;
            cin >> s;
            inv.insert(s);
        }
        vector<string> acr;
        vector<vector<string>> words;
        lli i = 0;
        while(true)
        {
            string s1, s2;
            getline(cin,s1);
            if(s1 == "\0") continue;
            if(s1 == "LAST CASE") break;

            stringstream x(s1);
            getline(x,s2,' ');
            transform(range(s2), s2.begin(), ::tolower);
            acr.push_back(s2);
            words.push_back(vector<string>());
            while(getline(x,s2,' '))
            {
                if(inv.find(s2) == inv.end()) words[i].push_back(s2);
            }
            i++;
        }

        for(lli i = 0; i < acr.size(); i++)
        {
            lli res = acmaker(words[i],acr[i]);

            transform(range(acr[i]), acr[i].begin(), ::toupper);
            if(res == 0) cout << acr[i] << " is not a valid abbreviation\n";
            else cout << acr[i] << " can be formed in " << res << " ways\n";
        }
    }
    return 0;
}