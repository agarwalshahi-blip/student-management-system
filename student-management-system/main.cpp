#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;
struct Student { string roll, name; double marks; string grade() const { return marks>=90?"A+":marks>=80?"A":marks>=70?"B":marks>=60?"C":marks>=40?"D":"F"; } };
string ask(const string& prompt) { cout<<prompt; string s; if(!getline(cin,s)) exit(0); return s; }
string required(const string& prompt) { while(true){ auto s=ask(prompt); if(s.find_first_not_of(" \t")!=string::npos && s.find('|')==string::npos) return s; cout<<"Enter nonempty text without |.\n"; } }
double marksInput(){ while(true){istringstream in(ask("Marks (0-100): ")); double n; char extra; if(in>>n && !(in>>extra) && isfinite(n) && n>=0 && n<=100) return n; cout<<"Invalid marks.\n";} }
class StudentManager {
 vector<Student> records;
 const string path="students.txt";
 bool save(const vector<Student>& next){ ofstream out(path); if(!out){cout<<"Cannot open storage file.\n";return false;} for(auto&s:next) out<<s.roll<<'|'<<s.name<<'|'<<setprecision(15)<<s.marks<<'\n'; out.close(); if(!out){cout<<"Storage write failed.\n";return false;} records=next; return true; }
 int find(const string& roll) const {for(size_t i=0;i<records.size();i++) if(records[i].roll==roll)return static_cast<int>(i);return -1;}
 void show(const Student&s) const {cout<<s.roll<<" | "<<s.name<<" | "<<s.marks<<" | "<<s.grade()<<'\n';}
public:
 StudentManager(){ifstream in(path); string line; while(getline(in,line)){istringstream row(line); Student s; string m; if(getline(row,s.roll,'|')&&getline(row,s.name,'|')&&getline(row,m)){istringstream v(m);char extra;if(v>>s.marks && !(v>>extra) && isfinite(s.marks)&&s.marks>=0&&s.marks<=100&&find(s.roll)<0)records.push_back(s);}}}
 void run(){while(true){cout<<"\n=== STUDENT MANAGEMENT SYSTEM ===\n1. Add\n2. View all\n3. Search\n4. Update\n5. Delete\n6. Statistics\n7. Exit\n";auto c=ask("Choice: "); if(c=="7")break; if(c=="1"){auto roll=required("Roll number: ");if(find(roll)>=0){cout<<"Roll already exists.\n";continue;}auto name=required("Name: ");auto marks=marksInput();auto next=records;next.push_back({roll,name,marks});if(save(next))cout<<"Added.\n";}else if(c=="2"){cout<<"Roll | Name | Marks | Grade\n";for(auto&s:records)show(s);if(records.empty())cout<<"No records.\n";}else if(c=="3"||c=="4"||c=="5"){int i=find(required("Roll number: "));if(i<0){cout<<"Not found.\n";continue;}show(records[i]);if(c=="4"){auto next=records;next[i].name=required("New name: ");next[i].marks=marksInput();if(save(next))cout<<"Updated.\n";}if(c=="5"&&ask("Delete? (y/n): ")=="y"){auto next=records;next.erase(next.begin()+i);if(save(next))cout<<"Deleted.\n";}}else if(c=="6"){if(records.empty()){cout<<"No records.\n";continue;}double sum=0;int pass=0;for(auto&s:records){sum+=s.marks;pass+=s.marks>=40;}cout<<"Students: "<<records.size()<<"\nAverage: "<<sum/records.size()<<"\nPassed: "<<pass<<"\nFailed: "<<records.size()-pass<<'\n';}else cout<<"Invalid choice.\n";}}
};
int main(){StudentManager manager;manager.run();}
