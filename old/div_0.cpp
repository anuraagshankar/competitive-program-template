#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

typedef long long int lli;

int main()
{
    lli t;
    cin >> t;
    while(t--)
    {
        lli n, k;
        cin >> n >> k;
        vector<lli> a(k,0);
        lli maxR = -1, maxCount = 0;
        for(lli i = 0; i < n; i++)
        {
            lli x;
            cin >> x;
            lli r = k - x%k;
            if(r != k)
            {
                a[r] += 1;
                if(a[r] > maxCount)
                {
                    maxCount = a[r];
                    maxR = r;
                }
                else if(a[r] == maxCount && r > maxR) maxR = r;
            }
        }
        if(maxR == -1) cout << 0 << '\n';
        else cout << k*(maxCount-1) + maxR + 1 << '\n';
    }
}