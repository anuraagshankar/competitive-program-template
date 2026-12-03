#include <bits/stdc++.h>
#include <tuple>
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
#define INF 1e18
#define fast_io                                                                \
  ios::sync_with_stdio(0);                                                     \
  cin.tie(0);                                                                  \
  cout.tie(0);
#define vinput(x, n)                                                           \
  for (ll ix = 0; ix < n; ix++)                                                \
    cin >> x[ix];
#define vprint(x, a, n)                                                        \
  for (ll ix = a; ix < a + n; ix++)                                            \
    cout << x[ix] << ' ';                                                      \
  cout << '\n';
#define mprint(x, r, c)                                                        \
  for (ll ix = 0; ix < r; ix++) {                                              \
    for (ll jdx = 0; jdx < c; jdx++)                                           \
      cout << x[ix][jdx] << ' ';                                               \
    cout << '\n';                                                              \
  }
#define print(x) cout << x << '\n'
#define printc(ix, x) cout << "Case #" << ix << ": " << x << endl
#define yes print("YES")
#define no print("NO")
#define all(x) x.begin(), x.end()
#define rev(x) x.rbegin(), x.rend()
#define FOR(i, st, n) for (ll i = st; i < n; i++)
#define FORR(i, n, en) for (ll i = n - 1; i >= en; i--)
#define FORM(m, i) for (mi i = m.begin(); i != m.end(); i++)
#define F first
#define S second
#define mp make_pair
#define pb push_back
#define ins insert
#define LB lower_bound
#define UB upper_bound
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

// random integer in [l, r], inclusive
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

ll min(ll &x, ll &y) { return (x < y) ? x : y; }
ll max(ll &x, ll &y) { return (x > y) ? x : y; }

ll add(const ll &x, const ll &y, const ll &m) {
  return ((x % m + y % m) % m + m) % m;
}
ll sub(const ll &x, const ll &y, const ll &m) {
  return ((x % m - y % m) % m + m) % m;
}
ll mul(const ll &x, const ll &y, const ll &m) {
  return ((x % m * y % m) % m + m) % m;
}

ll nc2(const ll &x) { return x * (x - 1) / 2; }

ll gcdExtended(ll a, ll b, ll *x, ll *y) {
  if (a == 0) {
    *x = 0, *y = 1;
    return b;
  }

  ll x1, y1;
  ll gcd = gcdExtended(b % a, a, &x1, &y1);
  *x = y1 - (b / a) * x1;
  *y = x1;

  return gcd;
}
ll modInverse(ll b, ll m) {
  ll x, y;
  ll g = gcdExtended(b, m, &x, &y);
  if (g != 1)
    return -1;
  return (x % m + m) % m;
}
ll modDivide(ll a, ll b, ll m) {
  a = a % m;
  ll inv = modInverse(b, m);
  return (inv * a) % m;
}
bool isSquare(ll x) {
  ll y = sqrt(x);
  return y * y == x;
}
bool isPrime(ll x) {
  if (x == 1)
    return false;
  for (ll i = 2; i <= sqrt(x); i++) {
    if (x % i == 0)
      return false;
  }
  return true;
}
bool sortbysec(const pair<ll, ll> &a, const pair<ll, ll> &b) {
  return (a.second < b.second);
}
int sign(ll x) {
  if (x < 0)
    return -1;
  else if (x > 0)
    return 1;
  else
    return 0;
}
vll prefix(const vll &a) {
  ll n = a.size();
  if (n == 0)
    return {};
  vll res(n, 0);
  res[0] = a[0];
  for (ll i = 1; i < n; i++)
    res[i] = res[i - 1] + a[i];
  return res;
}
vll suffix(const vll &a) {
  ll n = a.size();
  vll res(n, 0);
  res[n - 1] = a[n - 1];
  FORR(i, n - 1, 0)
  res[i] = res[i + 1] + a[i];
  return res;
}
ll sum(const vll &a) {
  ll res = 0;
  FOR(i, 0, a.size())
  res += a[i];
  return res;
}
vll primesTillN(ll n) {
  vb prime(n + 1, true);
  for (ll p = 2; p * p <= n; p++) {
    if (prime[p] == true) {
      for (ll i = p * p; i <= n; i += p)
        prime[i] = false;
    }
  }

  vll res;
  for (ll i = 2; i <= n; i++)
    if (prime[i])
      res.push_back(i);
  return res;
}

ll MAXN = 200005;
ll spf[200005];
void sieve() {
  spf[1] = 1;
  for (ll i = 2; i < MAXN; i++)
    spf[i] = i;

  for (ll i = 4; i < MAXN; i += 2)
    spf[i] = 2;

  for (ll i = 3; i * i < MAXN; i++) {
    if (spf[i] == i) {
      for (ll j = i * i; j < MAXN; j += i)
        if (spf[j] == j)
          spf[j] = i;
    }
  }
}
mll getFactorization(ll x) {
  mll ret;
  while (x != 1) {
    ret[spf[x]]++;
    x = x / spf[x];
  }
  return ret;
}

vll getDivisors(ll n) {
  if (n == 1)
    return {1};
  vll v1, v2;
  for (ll i = 1; i * i <= n; i++) {
    if (n % i == 0) {
      if (n / i == i)
        v1.pb(i);
      else {
        v1.pb(i);
        v2.pb(n / i);
      }
    }
  }
  FORR(i, v2.size(), 0)
  v1.pb(v2[i]);
  return v1;
}
vll getPrimeDivisors(ll n) {
  ll d = 2;
  vll ans;
  while (d * d <= n) {
    bool este = false;
    while (n % d == 0) {
      n /= d;
      este = true;
    }
    if (este) {
      ans.pb(d);
    }
    d++;
  }
  if (n != 1) {
    ans.pb(n);
  }
  return ans;
}

ll ncr(ll n, ll r, ll m) {
  if (r > n || n < 0 || r < 0)
    return 0;
  ll ans = 1;
  FOR(i, 0, r)
  ans = modDivide(mul(ans, n - i, m), i + 1, m);
  return ans;
}

ll fun(ll r, ll n, vll a) {
  vll b;
  FOR(i,0,10) {
    b.pb(rnd(0, r));
  }

  FOR(i,0,n) {
    FOR(j,0,10) {
      b[j] = max(min(b[j]+a[i], r), 0ll);
    }
  }

  FOR(i,1,10) {
    if(b[i] != b[i-1]) return -1;
  }

  return b[0];
}

void solve(ll cs) {
  ll n;
    cin >> n;
    vpll a(n);
    FOR(i,0,n) {
      ll x;
      cin >> x;
      a[i] = {x, i};
    }
    sort(all(a));

    vll b;
    FOR(i,0,n) {
      b.pb(a[i].S);
    }

    // vprint(b,0,n);

    // find smallest integer difference to your right
    set<ll> s;
    s.ins(b[n-1]);
    ll ans = 0;
    for(ll i=n-2; i >= 0; i--) {
      auto it = s.lower_bound(b[i]);
      if(it == s.end()) {
        ll val = *(s.rbegin());
        ans += abs(val-b[i]);
        s.ins(b[i]);
        continue;
      }
      ll up = *it;
      if (it != s.begin()) {
        --it;
        ll down = *it;
        ans += min(abs(b[i]-up), abs(b[i]-down));
      }
      else {
        ans += abs(b[i]-up);
      }
      s.ins(b[i]);
      // print(ans);
    }
    print(ans);
}

int main() {
  fast_io;
#ifndef ONLINE_JUDGE
  freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);
#endif
  // sieve();
  ll t = 1;
  // cin >> t;
  ll cs = 0;
  while (t--) {
    cs++;
    solve(cs);
  }
  return 0;
}