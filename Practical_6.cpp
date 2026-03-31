#include<iostream>
#include<string>
using namespace std;

string s;
int i=0;
bool S();
bool L();
bool Lp();

bool S()
{
    int start = i;

    if(i<s.length() && s[i]=='a')
    {
        i++;
        return true;
    }

    i = start;

    if(i<s.length() && s[i]=='(')
    {
        i++;
        if(L() && i<s.length() && s[i]==')')
        {
            i++;
            return true;
        }
    }

    i = start;
    return false;
}

bool L()
{
    if(S()){
        return Lp();
    }
    return false;
}

bool Lp()
{
    if(i<s.length() && s[i]==',')
    {
        i++;
        if(S()){
            return Lp();
        }
        return false;
    }
    return true;
}

int main()
{
    while(1){
	cout<<"\n\nenter string: ";
    getline(cin, s);

    string t="";
    for(int j=0;j<s.length();j++)
    {
        if(s[j]!=' '){
            t+=s[j];
        }
    }
    s=t;
    if(S() && i==s.length()){
        cout<<"Valid string";
    }
    else{
        cout<<"Invalid string";
    }
}
    return 0;
}
