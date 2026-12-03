#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;

typedef long long int lli;

int main()
{
    lli t;
    cin >> t;
    while(t--)
    {
        lli x,y,n;
        cin >> x >> y >> n;
        lli lambda = (n-y)/x;
        lli k = lambda*x + y;
        cout << k << '\n';
    }
}