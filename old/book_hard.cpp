#include <iostream>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include <unordered_set>
using namespace std;

typedef long long int lli;
typedef vector<pair<lli,lli>> vp;

bool sortbysec(const pair<lli,lli> &a,const pair<lli,lli> &b) 
{ 
    return (a.second < b.second); 
} 

void book_hard(vp a, vp b, vp c, vp d, lli m, lli k)
{
    lli i=0, j=0, h=0, total=0;
    unordered_set<lli> books;

    while(i+j < k)
    {
        if(i == a.size())
        {
            total += c[j].second;
            books.insert(c[j].first);
            j++;
            continue;
        }
        else if (j == c.size())
        {
            total += a[i].second;
            books.insert(a[i].first);
            i++;
            continue;
        }
        
        if(a[i].second < c[j].second)
        {
            total += a[i].second;
            books.insert(a[i].first);
            i++;
        }
        else
        {
            total += c[j].second;
            books.insert(c[j].first);
            j++;
        }
    }
    while(h+j < k)
    {
        if(h == b.size())
        {
            total += c[j].second;
            books.insert(c[j].first);
            j++;
            if(i)
            {
                i--;
                total -= a[i].second;
                books.erase(a[i].first);
            }
            continue;
        }
        else if (j == c.size())
        {
            total += b[h].second;
            books.insert(b[h].first);
            h++;
            continue;
        }
        
        if(i)
        {
            if(c[j].second <= a[i-1].second+b[h].second)
            {
                total += c[j].second;
                books.insert(c[j].first);
                j++;
                i--;
                total -= a[i].second;
                books.erase(a[i].first);
                continue;
            }
        }

        if(b[h].second < c[j].second)
        {
            total += b[h].second;
            books.insert(b[h].first);
            h++;
        }
        else
        {
            total += c[j].second;
            books.insert(c[j].first);
            j++;
            if(i)
            {
                i--;
                total -= a[i].second;
                books.erase(a[i].first);
            }
            continue;
        }      
    }

    if(books.size() > m)
    {
        if(books.size()-m > c.size()-j)
        {
            cout << -1 << '\n';
            return;
        }
        while(books.size() != m)
        {
            if(i)
            {
                i--;
                books.erase(a[i].first);
                total -= a[i].second;
            }
            else
            {
                cout << -1 << '\n';
                return;
            }

            if(h)
            {
                h--;
                books.erase(b[h].first);
                total -= b[h].second;
            }
            else
            {
                cout << -1 << '\n';
                return;
            }

            books.insert(c[j].first);
            total += c[j].second;
            j++;
        }

        /*if(d.size() && j < c.size() && i && h)
        {
            lli l = 0;
            while(d[l].second+c[j].second < a[i-1].second+b[h-1].second)
            {
                books.insert(d[l].first);
                books.insert(c[j].first);
                total += d[l].second;
                total += c[j].second;
                l++; j++; i--; h--;
                books.erase(a[i].first);
                books.erase(b[h].first);
                total -= a[i].second;
                total -= b[h].second;

                if(l==d.size() || j==c.size() || (!i) || (!h)) break;
            }
        }*/
    }
    else if(books.size() < m)
    {
        set<pair<lli,lli>> rem;
        for(lli x = i; x < a.size(); x++) rem.insert({a[x].second,a[x].first});
        for(lli x = h; x < b.size(); x++) rem.insert({b[x].second,b[x].first});
        for(lli x = j; x < c.size(); x++) rem.insert({c[x].second,c[x].first});
        for(lli x = 0; x < d.size(); x++) rem.insert({d[x].second,d[x].first});

        while(books.size() < m)
        {
            pair<lli,lli> p = (*rem.begin());
            rem.erase(rem.begin());
            books.insert(p.second);
            total += p.first;
        }
    }

    cout << total << '\n';
    for(unordered_set<lli>::iterator it = books.begin(); it != books.end(); it++) cout << (*it) << ' ';
    cout << '\n';
}

int main()
{
    lli n,m,k;
    cin >> n >> m >> k;
    vp a,b,c,d; // a,b,both,none
    for(lli i = 1; i <= n; i++)
    {
        lli x,y,z;
        cin >> x >> y >> z;
        if(y && !z) a.push_back({i,x});
        else if(!y && z) b.push_back({i,x});
        else if(y && z) c.push_back({i,x});
        else d.push_back({i,x});
    }

    sort(a.begin(), a.end(), sortbysec);
    sort(b.begin(), b.end(), sortbysec);
    sort(c.begin(), c.end(), sortbysec);
    sort(d.begin(), d.end(), sortbysec);

    if(a.size()+c.size()<k || b.size()+c.size()<k) cout << -1 << '\n';
    else if(n<m || m+c.size()<2*k) cout << -1 << '\n';
    else book_hard(a,b,c,d,m,k);
}