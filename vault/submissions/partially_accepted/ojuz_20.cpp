//@EXPECTED_SCORE: 20
// https://oj.uz/submission/1322581
#include<bits/stdc++.h>
using namespace std;
long long m,l;
long long a[128],b[128];
long long cnt0;
long long s1,s2,s;
void read()
{
    cin>>m>>l;
    for(long long i=m;i>=1;i--)
    {
        cin>>b[i];
        s1+=b[i]*i;
    }
    cin>>cnt0;
    for(long long i=1;i<=m;i++)
    {
        cin>>a[i];
        s2+=a[i]*i;
    }
    s=max(s1,s2);
}

long long dpx[1000001][2];
long long dpy[1000001][2];
void solve()
{
    for(long long i=1;i<=s;i++)
        dpx[i][0]=dpy[i][0]=dpx[i][1]=dpy[i][1]=-1;
    for(long long i=1;i<=m;i++)
    {
        //cout<<"!! "<<i<<'\n';
        long long cr=i%2;
        long long od=1^(i%2);

        for(long long j=0;j<=s;j++)
        {
            if(dpx[j][od]!=-1)
            for(long long c=0;c<=a[i];c++)
            {
                if(dpx[j+c*i][cr]==-1)dpx[j+c*i][cr]=dpx[j][od]+c;
                dpx[j+c*i][cr]=max(dpx[j+c*i][cr],dpx[j][od]+c);
            }

            if(dpy[j][od]!=-1)
            for(long long c=0;c<=b[i];c++)
            {
                if(dpy[j+c*i][cr]==-1)dpy[j+c*i][cr]=dpy[j][od]+c;
                dpy[j+c*i][cr]=max(dpy[j+c*i][cr],dpy[j][od]+c);
            }

            //cout<<j<<" - "<<dpx[j][cr]<<" "<<dpy[j][cr]<<'\n';
        }
    }

    long long ans=-1;
    //cout<<"! "<<s<<'\n';
    if(abs(l)>s)
    {
        cout<<"impossible"<<'\n';
        return;
    }

    for(long long x=0;x<=s2;x++)
    {
        long long y=l-x;
        if(y>0||abs(y)>s1)continue;
        y=-y;
        long long h=m%2;

        if(dpx[x][h]!=-1&&dpy[y][h]!=-1)
            ans=max(ans,dpx[x][h]+dpy[y][h]);
        //cout<<x<<" "<<dpx[x][h]<<" "<<dpy[x][h]<<'\n';
    }

    if(ans==-1)cout<<"impossible"<<'\n';
    else cout<<ans+cnt0<<'\n';
}

int main()
{
    read();
    solve();
    return 0;
}
