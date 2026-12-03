#include <bits/stdc++.h>
using namespace std;

typedef long long int lli;

struct point
{
    lli x, y;
};

lli getLayers(set<pair<lli, point>> points, vector<point> c, deque<point> selected, lli layer)
{
    if(selected.size()+points.size() < 3) return layer;
    
    
    for(set<pair<lli, point>>::iterator it = points.begin(); it != points.end(); it++)
    {
        set<pair<lli, point>> temp = points;
        temp.erase(*it);
        point p = it->second;
        if(selected.size() < 2) selected.push_back(p);
        else
        {
            lli x1=selected[0].x, y1=selected[0].y, x2=selected[selected.size()-1].x, y2=selected[selected.size()-1].y;
            
        }
    }
}

vector<lli> contain(vector<point> p, vector<point> q)
{
    vector<lli> layers;
    for(int i = 0; i < q.size(); i++)
    {
        set<pair<lli, point>> points;
        lli x=q[i].x, y=q[i].y;
        for(int j = 0; j < p.size(); j++)
        {
            lli x1=p[j].x, y1=p[j].y, d=pow(x-x1,2)+pow(y=y1,2);
            points.insert(d, {x1,y1});
        }
    }
    return layers;
}

int main() 
{
    int t;
    cin >> t;
    while(t--)
    {
        int n, q;
        cin >> n >> q;
        vector<point> points, queries;
        for(int i = 0; i < n; i++)
        {
            lli x, y;
            cin >> x >> y;
            points.push_back({x,y});
        }
        for(int i = 0; i < q; i++)
        {
            lli x, y;
            cin >> x >> y;
            queries.push_back({x,y});
        }
        
    }
	return 0;
}
