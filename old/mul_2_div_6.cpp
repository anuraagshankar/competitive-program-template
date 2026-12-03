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
        lli n;
        cin >> n;
        if(n == 1) cout << 0 << '\n';
        else if(n % 3) cout << -1 << '\n';
        else
        {
            lli c2 = 0, c3 = 0, x = n;
            while(x%3 == 0)
            {
                x /= 3;
                c3++;
            }
            if(x == 1)
            {
                cout << 2*c3 << '\n';
                continue;
            }
            while(x%2 == 0)
            {
                x /= 2;
                c2++;
            }
            if(x > 1 || c2 > c3) cout << -1 << '\n';
            else cout << 2*c3 - c2 << '\n';
        }
    }
}