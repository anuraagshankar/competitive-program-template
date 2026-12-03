#include <iostream>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
using namespace std;

typedef long long int lli;

lli book_easy(vector<int> a, vector<int> b, vector<int> both, lli k)
{
    if(a.size()+both.size()<k || b.size()+both.size()<k) return -1;

    lli i = 0, j = 0, h = 0, total = 0;
    
    while(i+j < k)
    {
        if(i == a.size())
        {
            total += both[j++];
            continue;
        }
        else if (j == both.size())
        {
            total += a[i++];
            continue;
        }
        
        if(a[i] < both[j])
        {
            total += a[i++];
        }
        else
        {
            total += both[j++];
        }
        
    }

    while(h+j < k)
    {
        if(h == b.size())
        {
            total += both[j++];
            if(i) total -= a[--i];
            continue;
        }
        else if (j == both.size())
        {
            total += b[h++];
            continue;
        }
        
        if(i)
        {
            if(both[j] <= a[i-1]+b[h])
            {
                total += both[j++];
                total -= a[--i];
                continue;
            }
        }

        if(b[h] < both[j])
        {
            total += b[h++];
        }
        else
        {
            total += both[j++];
            if(i) total -= a[--i];
        }
        
    }
    return total;
}

int main()
{
    lli n, k;
    cin >> n >> k;
    vector<int> a, b, both, none;
    for(lli i = 0; i < n; i++)
    {
        int x,y,z;
        cin >> x >> y >> z;
        if(y & z) both.push_back(x);
        else if(y & !z) a.push_back(x);
        else if(!y & z) b.push_back(x);
    }
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    sort(both.begin(), both.end());
    cout << book_easy(a,b,both,k) << '\n';
}