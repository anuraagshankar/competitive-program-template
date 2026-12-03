#include <iostream>
#include <vector>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <math.h>
#define fast_io ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
using namespace std;
typedef long long int lli;
typedef set<lli>::iterator si;
typedef set<lli>::reverse_iterator rsi;
typedef unordered_set<lli>::iterator usi;
typedef map<lli,lli>::iterator mi;
typedef map<lli,lli>::reverse_iterator rmi;
typedef unordered_map<lli,lli>::iterator umi;
typedef pair<lli,lli> pll;

lli min(lli &x, lli &y)
{
    return (x<y)?x:y;
}

void chfnswps(map<lli,lli> &a, map<lli,lli> &b)
{
    if(a == b)
    {
        cout << 0 << '\n';
        return;
    }
    
    map<lli,lli> temp = a;
    for(mi i = temp.begin(); i != temp.end(); i++)
    {
        mi j = b.find(i->first);
        if(j != b.end())
        {
            if((i->second)%2 || b[i->first]%2)
            {
                if(a[i->first] > b[i->first])
                {
                    a[i->first] -= b[i->first];
                    b.erase(i->first);
                }
                else if(a[i->first] < b[i->first])
                {
                    b[i->first] -= a[i->first];
                    a.erase(i->first);
                }
                else
                {
                    a.erase(i->first);
                    b.erase(i->first);
                }
            }
            else
            {
                lli k1 = i->first;
                i++; j++;
                if(i != temp.end() && j != b.end())
                {
                    lli k2 = i->first, k3 = j->first;
                    if(2*k1 > k2 || 2*k1 > k3)
                    {
                        i--;
                        if(a[i->first] > b[i->first])
                        {
                            a[i->first] -= b[i->first];
                            b.erase(i->first);
                        }
                        else if(a[i->first] < b[i->first])
                        {
                            b[i->first] -= a[i->first];
                            a.erase(i->first);
                        }
                        else
                        {
                            a.erase(i->first);
                            b.erase(i->first);
                        }
                    }
                }
            }
            
        }
    }
    
    mi i = a.begin();
    rmi j = b.rbegin();
    lli cost = 0;
    for(;i != a.end(), j != b.rend();)
    {
        if((i->second)%2 || (j->second)%2)
        {
            cout << -1 << '\n';
            return;
        }
        
        cost += min(i->first,j->first);
        a[i->first] -= 2;
        b[j->first] -= 2;
        if(!a[i->first]) i++;
        if(!b[j->first]) j++;
    }
    cout << cost << '\n';
}

int main() 
{
	fast_io;
	lli t;
	cin >> t;
	while(t--)
	{
	    lli n;
	    cin >> n;
	    map<lli,lli> a,b;
	    for(lli i = 0; i < n; i++)
	    {
	        lli x;
	        cin >> x;
	        if(a.find(x) == a.end()) a[x] = 1;
	        else a[x] += 1;
	    }
	    for(lli i = 0; i < n; i++)
	    {
	        lli x;
	        cin >> x;
	        if(b.find(x) == b.end()) b[x] = 1;
	        else b[x] += 1;
	    }
	    chfnswps(a,b);
	}
	return 0;
}
