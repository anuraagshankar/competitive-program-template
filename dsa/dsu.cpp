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
typedef map<lli, lli>::iterator mi;
typedef map<lli, lli>::reverse_iterator rmi;
typedef unordered_map<lli, lli>::iterator umi;
typedef pair<lli, lli> pll;
typedef map<lli, lli> mll;
typedef vector<lli> vll;
typedef vector<pll> vpll;
typedef vector<vll> vvll;
#define M1 1000000007
#define M2 998244353
#define fast_io              \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);
#define vinput(x, n)                  \
    for (lli idx = 0; idx < n; idx++) \
        cin >> x[idx];
#define vprint(x, a, n)                   \
    for (lli idx = a; idx < a + n; idx++) \
        cout << x[idx] << ' ';            \
    cout << '\n';
#define mprint(x, r, c)                   \
    for (lli idx = 0; idx < r; idx++)     \
    {                                     \
        for (lli jdx = 0; jdx < c; jdx++) \
            cout << x[idx][jdx] << ' ';   \
        cout << '\n';                     \
    }
#define print(x) cout << x << '\n'
#define printc(idx, x) cout << "Case #" << idx << ": " << x << endl
#define yes print("YES")
#define no print("NO")
#define range(x) x.begin(), x.end()
lli min(lli &x, lli &y)
{
    return (x < y) ? x : y;
}
lli max(lli &x, lli &y) { return (x > y) ? x : y; }

lli gcdExtended(lli a, lli b, lli *x, lli *y)
{
    if (a == 0)
    {
        *x = 0, *y = 1;
        return b;
    }

    lli x1, y1;
    lli gcd = gcdExtended(b % a, a, &x1, &y1);
    *x = y1 - (b / a) * x1;
    *y = x1;

    return gcd;
}
lli modInverse(lli b, lli m)
{
    lli x, y;
    lli g = gcdExtended(b, m, &x, &y);
    if (g != 1)
        return -1;
    return (x % m + m) % m;
}
lli modDivide(lli a, lli b, lli m)
{
    a = a % m;
    lli inv = modInverse(b, m);
    return (inv * a) % m;
}
bool isPrime(lli x)
{
    for (lli i = 2; i <= sqrt(x); i++)
    {
        if (x % i == 0)
            return false;
    }
    return true;
}

class dsu
{
    vll parent;
    vll rank;

public:
    dsu(lli n);
    lli find_set(lli v);
    void union_sets(lli a, lli b);
};

dsu::dsu(lli n)
{
    for (lli i = 0; i < n; i++)
    {
        parent.push_back(i);
        rank.push_back(0);
    }
}

lli dsu::find_set(lli v)
{
    if (v == parent[v])
        return v;
    return parent[v] = find_set(parent[v]);
}

void dsu::union_sets(lli a, lli b)
{
    a = find_set(a);
    b = find_set(b);
    if (a != b)
    {
        if (rank[a] < rank[b])
            swap(a, b);
        parent[b] = a;
        if (rank[a] == rank[b])
            rank[a]++;
    }
}

int main()
{
    fast_io;
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    lli t = 1;
    cin >> t;
    lli c = 0;
    while (t--)
    {
        c++;
    }
    return 0;
}