#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

struct Student{
    int id;
    string name;
    int age;
    string branch;
};

vector<Student> load(){
    vector<Student> v;
    ifstream f("students.txt");
    string line;
    while(getline(f,line)){
        if(line.empty()) continue;
        stringstream ss(line);
        Student s; string age;
        getline(ss,line,','); s.id=stoi(line);
        getline(ss,s.name,',');
        getline(ss,age,','); s.age=stoi(age);
        getline(ss,s.branch);
        v.push_back(s);
    }
    return v;
}
void save(const vector<Student>& v){
    ofstream f("students.txt");
    for(auto &s:v)
        f<<s.id<<","<<s.name<<","<<s.age<<","<<s.branch<<"\n";
}
int main(){
    while(true){
        cout<<"\n1.Add\n2.View\n3.Search\n4.Update\n5.Delete\n6.Exit\nChoice: ";
        int c; cin>>c;
        auto v=load();
        if(c==1){
            Student s;
            cout<<"ID: ";cin>>s.id;
            cin.ignore();
            cout<<"Name: ";getline(cin,s.name);
            cout<<"Age: ";cin>>s.age;
            cin.ignore();
            cout<<"Branch: ";getline(cin,s.branch);
            v.push_back(s); save(v);
        }else if(c==2){
            for(auto&s:v) cout<<s.id<<" | "<<s.name<<" | "<<s.age<<" | "<<s.branch<<"\n";
        }else if(c==3){
            int id; cout<<"ID: ";cin>>id;
            bool ok=false;
            for(auto&s:v) if(s.id==id){cout<<s.name<<" "<<s.age<<" "<<s.branch<<"\n"; ok=true;}
            if(!ok) cout<<"Not found\n";
        }else if(c==4){
            int id; cout<<"ID: ";cin>>id; cin.ignore();
            for(auto &s:v) if(s.id==id){
                cout<<"New Name: ";getline(cin,s.name);
                cout<<"New Age: ";cin>>s.age; cin.ignore();
                cout<<"New Branch: ";getline(cin,s.branch);
            }
            save(v);
        }else if(c==5){
            int id; cout<<"ID: ";cin>>id;
            vector<Student> nv;
            for(auto&s:v) if(s.id!=id) nv.push_back(s);
            save(nv);
        }else break;
    }
}
