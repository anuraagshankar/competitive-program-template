#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
#include <math.h>
using namespace std;

typedef long long int lli;

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        string s;
        int n;
        cin >> n;
        cin >> s;
        int x = 0, max = 0;
        for(int i = 0; i < n; i++)
        {
            if(s[i] == '(') x--;
            else x++;

            if(x > max) max = x;
        }
        cout << max << '\n';
    }
}