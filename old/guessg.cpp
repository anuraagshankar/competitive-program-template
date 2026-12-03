#include <bits/stdc++.h>
using namespace std;

typedef long long int lli;

void guessg(lli n)
{
    queue<pair<lli,lli>> limits;
    limits.push({1,n});
    
    while(true)
    {
        queue<pair<lli,lli>> temp;
        while(!limits.empty())
        {
            pair<lli,lli> p = limits.front();
            cout << p.first << ", " << p.second << '\n';
            lli n_2 = (p.first+p.second)/2;
            lli n_4 = (p.first+n_2)/2;
            lli n3_4 = (n_2+p.second)/2;
            char r;
            
            if(p.first >= p.second)
            {
                cout << p.first << '\n';
                cin >> r;
                if(r == 'E') return;
                
                limits.pop();
                continue;
            }
            
            cout << n_2 << '\n';
            cin >> r;
            
            if(r == 'E') return;
            
            if(r == 'L') // L__
            {
                cout << n3_4 << '\n';
                cin >> r;
                
                if(r == 'E') return;
                
                if(r == 'L') // LL_
                    temp.push({p.first, n3_4-1});
                    
                else // LG_
                {
                    cout << n_4 << '\n';
                    cin >> r;
                    
                    if(r == 'E') return;
                    
                    if(r == 'L') // LGL
                        temp.push({p.first, n_4-1});
                    else // LGG
                        temp.push({n_4+1, n_2-1});
                        
                    temp.push({n3_4+1, p.second});
                    
                }
            }
            
            else // G__
            {
                cout << n_4 << '\n';
                cin >> r;
                
                if(r == 'E') return;
                
                if(r == 'G') // GG_
                    temp.push({n_4+1, p.second});
                    
                else // GL_
                {
                    cout << n3_4 << '\n';
                    cin >> r;
                    
                    if(r == 'E') return;
                    
                    if(r == 'L') // GLL
                        temp.push({n_2+1, n3_4-1});
                    else // GLG
                        temp.push({n3_4+1, p.second});
                    
                    temp.push({p.first, n_4-1});
                }
            }
            
            limits.pop();
        }
        limits = temp;
    }
}

int main()
{
    lli n;
    cin >> n;
    guessg(n);
	return 0;
}
