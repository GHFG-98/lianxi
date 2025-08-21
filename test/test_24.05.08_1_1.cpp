#include <iostream>
#include <cstring>
#include <cmath>

using namespace std;
int dst[32];
int getid(string id)
    {   
        return stoi(id.substr(1));
    }

int getnumber(int dst[],string src)
    {
        if(src[0]=='a')
        {
            return dst[getid(src)];
        }
         return stoi(src);
    }
int main()
{    memset(dst, 0, sizeof(dst)); 
    string op;
    while(cin>>op)
    {   
        if(op=="MOV")
        {
            string dststr,src;
            cin>>dststr>>src;
            dst[getid(dststr)]=getnumber(dst,src);
        }
        else if(op=="ADD")
        {
            string dststr,src0,src1;
            cin>>dststr>>src0>>src1;
            dst[getid(dststr)]=getnumber(dst,src0)+getnumber(dst,src1);
        }
        else if(op=="SUB")
        {
            string dststr,src0,src1;
            cin>>dststr>>src0>>src1;
            dst[getid(dststr)]=getnumber(dst,src0)-getnumber(dst,src1);
        }
        else if(op=="MUL")
        {
           string dststr,src0,src1;
            cin>>dststr>>src0>>src1;
            dst[getid(dststr)]=getnumber(dst,src0)*getnumber(dst,src1);
        }
        else if(op=="DIV")
        {
            string dststr,src0,src1;
            cin>>dststr>>src0>>src1;
            dst[getid(dststr)]=(int)floor(getnumber(dst,src0)/getnumber(dst,src1));
        }
        else
        {
            string dststr;
            cin>>dststr;
            cout<<dst[getid(dststr)]<<endl;
        }
    }
    return 0;
    
}