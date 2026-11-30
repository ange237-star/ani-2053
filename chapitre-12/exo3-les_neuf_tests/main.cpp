#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct C {
    int I=60,E=0;
    bool ch=false;
    vector<string> f;
    bool has(string x) {
        for(string a:f)if(a==x)return true;
        return false;
    }
    void touch() {
        ch=true;
        if(has("DEPUIS_MODIF"))E=0;
    }
    bool tick(int d) {
        if(has("ZERO_IGNORE")&&d<=0)return false;
        if(d>0||has("NEGATIF_COMPTE"))E+=d;
        if(has("SANS_SALETE"))return E>=I;
        return ch&&(has("STRICT")?E>I:E>=I);
    }
    void saved() {
        if(!has("SAVED_GARDE_SALETE"))ch=false;
        if(!has("SAVED_GARDE_TEMPS"))E=0;
    }
    string path(string p) {
        if(has("SECOURS_FIXE"))return "secours.nkref.auto";
        if(has("SECOURS_EST_DOC"))return p;
        if(has("SANS_NOM_VIDE")&&p.empty())return "";
        return p.empty()?"planche-sans-nom.nkref.auto":p+".auto";
    }
}
;
int main() {
    string name,word;
    int detected=0,missed=0;
    vector<string> blind;
    while(cin>>name>>word) {
        vector<string> f;
        if(word!="AUCUN") {
            f.push_back(word);
            string x;
            while(cin.peek()==' ') {
                cin>>x;
                f.push_back(x);
            }
        }
        C c;
        c.f=f;
        vector<int> bad;
        bool yes=false;
        for(int i=0;i<3600;i++)if(c.tick(1))yes=true;
        if(yes)bad.push_back(1);
        c=C();
        c.f=f;
        c.touch();
        yes=false;
        for(int i=0;i<59;i++)if(c.tick(1))yes=true;
        if(yes)bad.push_back(2);
        if(!c.tick(1))bad.push_back(3);
        c=C();
        c.f=f;
        c.touch();
        for(int i=0;i<60;i++)c.tick(1);
        c.saved();
        yes=false;
        for(int i=0;i<120;i++)if(c.tick(1))yes=true;
        if(yes)bad.push_back(4);
        c.touch();
        if(!c.tick(0))bad.push_back(5);
        c=C();
        c.f=f;
        c.I=10;
        c.touch();
        c.saved();
        yes=false;
        for(int i=0;i<100;i++)if(c.tick(1))yes=true;
        if(yes)bad.push_back(6);
        c=C();
        c.f=f;
        string p="D:/planches/personnages.nkref";
        if(c.path(p)==p)bad.push_back(7);
        if(c.path(p).find(p)!=0)bad.push_back(8);
        if(c.path("").empty())bad.push_back(9);
        if(bad.empty()) {
            cout<<name<<" PASSE\n";
            if(!f.empty()) {
                missed++;
                blind.push_back(name);
            }
        } else {
            cout<<name<<" ECHOUE";
            for(int x:bad)cout<<" "<<x;
            cout<<"\n";
            if(!f.empty())detected++;
        }
    }
    cout<<"DETECTES "<<detected<<"\nNON_DETECTES "<<missed<<"\nANGLE_MORT";
    if(blind.empty())cout<<" AUCUN"; else for(string x:blind)cout<<" "<<x;
    cout<<"\n";
    return 0;
}
