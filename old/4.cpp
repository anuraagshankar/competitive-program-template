#include <bits/stdc++.h>
using namespace std;

typedef long long int lli;

struct req
{
    lli b, x, y;
};

bool compare(req r1, req r2)
{
    return (r1.b < r2.b);
}

lli max(lli x, lli y)
{
    return (x>y)?x:y;
}

lli val = -400;

lli value(vector<req> r, vector<int> chosen)
{
    lli p = -400, c = 100;
    for(int i = chosen.size()-1; i >= 0; i--)
    {
        p += 100;
        p += (c * r[chosen[i]].b);
        c -= 25;
    }
    return p;
}

bool valid(vector<req> r, vector<int> chosen, int x)
{
    for(int i = 0; i < chosen.size(); i++)
    {
        if(r[x].x == r[chosen[i]].x || r[x].y == r[chosen[i]].y) return false;
    }
    return true;
}

lli profit(vector<req> r, vector<int> chosen, int count)
{
    if(count == 4 || chosen.back() == r.size()-1)
    {
        return value(r, chosen);
    }
    
    for(int i = chosen.back()+1; i < r.size(); i++)
    {
        if(valid(r, chosen, i))
        {
            chosen.push_back(i);
            val = max(val, profit(r, chosen, count+1));
            chosen.pop_back();
        }
    }
    return val;
}

int main() 
{
	lli T;
	cin >> T;
	lli totalProfit = 0;
	while(T--)
	{
	    lli n;
	    cin >> n;
	    char m; lli t;
	    lli s[4][4];
	    for(lli i = 0; i < 4; i++)
	        for(lli j = 0;j < 4; j++) s[i][j] = 0;
	    for(lli i = 0; i < n; i++)
	    {
	        cin >> m >> t;
	        s[m-65][(t/3)%4]++;
	    }
	    vector<req> r;
	    for(lli i = 0; i < 4; i++)
	    {
	        for(lli j = 0; j < 4; j++)
	        {
	            if(s[i][j]) r.push_back({s[i][j], i, j});
	        }
	    }
	    sort(r.begin(), r.end(), compare);
	    for(int i = 0; i < r.size(); i++)
		{
			val = max(val, profit(r, {i}, 1));
		}
	    cout << val << endl;
	    totalProfit += val;
	    val = -400;
	}
	cout << totalProfit << endl;
	return 0;
}
