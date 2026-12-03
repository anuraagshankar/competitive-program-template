#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;

int main() {
    ll n, m;
    // whenever inputting values - >>
    // whenever outputting values - <<
    cin >> n >> m; // input value
    cout << n << endl; // endl for new line

    // ll n[100]; -> available in C as well
    // new in C++
    vector<ll> my_array(n); // 0,0,0,0,0,0,

    for(int i = 0; i < n; i++) {
        cin >> my_array[i];
    }
}