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
typedef map<ll, ll>::iterator mi;
typedef map<ll, ll>::reverse_iterator rmi;
typedef unordered_map<ll, ll>::iterator umi;
typedef pair<ll, ll> pll;
typedef map<ll, ll> mll;
typedef vector<ll> vll;
typedef vector<pll> vpll;
typedef vector<vll> vvll;
typedef vector<bool> vb;
#define M1 1000000007
#define M2 998244353
#define INF (1e9 + 7)
#define fast_io              \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);
#define vinput(x, n)              \
    for (ll ix = 0; ix < n; ix++) \
        cin >> x[ix];
#define vprint(x, a, n)               \
    for (ll ix = a; ix < a + n; ix++) \
        cout << x[ix] << ' ';         \
    cout << '\n';
#define mprint(x, r, c)                  \
    for (ll ix = 0; ix < r; ix++)        \
    {                                    \
        for (ll jdx = 0; jdx < c; jdx++) \
            cout << x[ix][jdx] << ' ';   \
        cout << '\n';                    \
    }
#define print(x) cout << x << '\n'
#define printc(ix, x) cout << "Case #" << ix << ": " << x << endl
#define yes print("YES")
#define no print("NO")
#define all(x) x.begin(), x.end()
#define FOR(i, n) for (ll i = 0; i < n; i++)
#define FORR(i, n) for (ll i = n - 1; i >= 0; i--)
#define F first
#define S second
#define mp make_pair

ll min(ll &x, ll &y)
{
    return (x < y) ? x : y;
}
ll max(ll &x, ll &y) { return (x > y) ? x : y; }

ll add(const ll &x, const ll &y, const ll &m) { return ((x % m + y % m) % m + m) % m; }
ll sub(const ll &x, const ll &y, const ll &m) { return ((x % m - y % m) % m + m) % m; }
ll mul(const ll &x, const ll &y, const ll &m) { return ((x % m * y % m) % m + m) % m; }

ll gcdExtended(ll a, ll b, ll *x, ll *y)
{
    if (a == 0)
    {
        *x = 0, *y = 1;
        return b;
    }

    ll x1, y1;
    ll gcd = gcdExtended(b % a, a, &x1, &y1);
    *x = y1 - (b / a) * x1;
    *y = x1;

    return gcd;
}
ll modInverse(ll b, ll m)
{
    ll x, y;
    ll g = gcdExtended(b, m, &x, &y);
    if (g != 1)
        return -1;
    return (x % m + m) % m;
}
ll modDivide(ll a, ll b, ll m)
{
    a = a % m;
    ll inv = modInverse(b, m);
    return (inv * a) % m;
}
bool isPrime(ll x)
{
    for (ll i = 2; i <= sqrt(x); i++)
    {
        if (x % i == 0)
            return false;
    }
    return true;
}
bool sortbysec(const pair<ll, ll> &a, const pair<ll, ll> &b)
{
    return (a.second < b.second);
}
int sign(ll x)
{
    if (x < 0)
        return -1;
    else if (x > 0)
        return 1;
    else
        return 0;
}
vll prefix(const vll &a)
{
    ll n = a.size();
    vll res(n, 0);
    res[0] = a[0];
    for (ll i = 1; i < n; i++)
        res[i] = res[i - 1] + a[i];
    return res;
}

class MinSegTree
{
    vll st;
    ll n;
    ll getMid(ll s, ll e) { return s + (e - s) / 2; }

public:
    MinSegTree(const vll &arr, ll n)
    {
        this->n = n;
        ll x = (ll)(ceil(log2(n)));
        ll max_size = 2 * (ll)pow(2, x) - 1;
        st = vll(max_size);
        constructSTUtil(arr, 0, n - 1, 0);
    }

    ll constructSTUtil(const vll &arr, ll ss, ll se, ll si)
    {
        if (ss == se)
        {
            st[si] = arr[ss];
            return arr[ss];
        }
        ll mid = getMid(ss, se);
        st[si] = min(constructSTUtil(arr, ss, mid, si * 2 + 1),
                     constructSTUtil(arr, mid + 1, se, si * 2 + 2));
        return st[si];
    }

    ll minUtil(ll ss, ll se, ll qs, ll qe, ll index)
    {
        if (qs <= ss && qe >= se)
            return st[index];
        if (se < qs || ss > qe)
            return INF;

        ll mid = getMid(ss, se);
        return min(minUtil(ss, mid, qs, qe, 2 * index + 1),
                   minUtil(mid + 1, se, qs, qe, 2 * index + 2));
    }

    ll min_query(ll qs, ll qe)
    {
        if (qs < 0 || qe > n - 1 || qs > qe)
            return INF;

        return minUtil(0, n - 1, qs, qe, 0);
    }
};

class MaxSegTree
{
    vll st;
    ll n;
    ll getMid(ll s, ll e) { return s + (e - s) / 2; }

public:
    MaxSegTree(const vll &arr, ll n)
    {
        this->n = n;
        ll x = (ll)(ceil(log2(n)));
        ll max_size = 2 * (ll)pow(2, x) - 1;
        st = vll(max_size);
        constructSTUtil(arr, 0, n - 1, 0);
    }

    ll constructSTUtil(const vll &arr, ll ss, ll se, ll si)
    {
        if (ss == se)
        {
            st[si] = arr[ss];
            return arr[ss];
        }
        ll mid = getMid(ss, se);
        st[si] = max(constructSTUtil(arr, ss, mid, si * 2 + 1),
                     constructSTUtil(arr, mid + 1, se, si * 2 + 2));
        return st[si];
    }

    ll maxUtil(ll ss, ll se, ll qs, ll qe, ll index)
    {
        if (qs <= ss && qe >= se)
            return st[index];
        if (se < qs || ss > qe)
            return -INF;

        ll mid = getMid(ss, se);
        return max(maxUtil(ss, mid, qs, qe, 2 * index + 1),
                   maxUtil(mid + 1, se, qs, qe, 2 * index + 2));
    }

    ll max_query(ll qs, ll qe)
    {
        if (qs < 0 || qe > n - 1 || qs > qe)
            return -INF;

        return maxUtil(0, n - 1, qs, qe, 0);
    }
};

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
    while (t--)
    {
        cs++;
    }
    return 0;
}