#include <bits/stdc++.h>
using namespace std;

typedef long long int lli;

lli chefrail(unordered_set<lli> x_neg, unordered_set<lli> x_pos, unordered_set<lli> y_neg, unordered_set<lli> y_pos)
{
    lli count = 0;
    for(unordered_set<lli>::iterator i = x_neg.begin(); i != x_neg.end(); i++)
    {
        for(unordered_set<lli>::iterator j = y_pos.begin(); j != y_pos.end(); j++)
        {
            if((*j)*(*j) % (*i) == 0)
            {
                lli x = (*j)*(*j) / (*i);
                if(x_pos.find(-x) != x_pos.end()) count++;
            }
        }
        for(unordered_set<lli>::iterator j = y_neg.begin(); j != y_neg.end(); j++)
        {
            if((*j)*(*j) % (*i) == 0)
            {
                lli x = (*j)*(*j) / (*i);
                if(x_pos.find(-x) != x_pos.end()) count++;
            }
        }
    }
    
    for(unordered_set<lli>::iterator i = y_neg.begin(); i != y_neg.end(); i++)
    {
        for(unordered_set<lli>::iterator j = x_neg.begin(); j != x_neg.end(); j++)
        {
            if((*j)*(*j) % (*i) == 0)
            {
                lli y = (*j)*(*j) / (*i);
                if(y_pos.find(-y) != y_pos.end()) count++;
            }
        }
        for(unordered_set<lli>::iterator j = x_pos.begin(); j != x_pos.end(); j++)
        {
            if((*j)*(*j) % (*i) == 0)
            {
                lli y = (*j)*(*j) / (*i);
                if(y_pos.find(-y) != y_pos.end()) count++;
            }
        }
    }
    
    return count;
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        lli n, m;
        cin >> n >> m;
        unordered_set<lli> x_neg, x_pos, y_neg, y_pos;
        lli x_min, x_max, y_min, y_max;
        lli c1 = 0, c2;
        for(lli i = 0; i < n; i++)
        {
            lli x;
            cin >> x;
            if(x < 0) x_neg.insert(x);
            else if(x > 0) x_pos.insert(x);
            else c1 += (n-1)*m;
        }
        for(lli i = 0; i < m; i++)
        {
            lli y;
            cin >> y;
            if(y < 0) y_neg.insert(y);
            else if(y > 0) y_pos.insert(y);
            else c1 += (m-1)*n;
        }
        c2 = chefrail(x_neg, x_pos, y_neg, y_pos);
        cout << c1+c2 << '\n';
    }
	return 0;
}
