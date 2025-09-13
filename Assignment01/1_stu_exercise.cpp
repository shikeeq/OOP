#include<iostream>
using namespace std;
struct student{
    int score1,score2,score3;
    string name;
};
typedef  struct student stu;
float avg_score1,avg_score2,avg_score3;
int max_score1,max_score2,max_score3,min_score1,min_score2,min_score3;
float avg_score(stu s){
    return (s.score1+s.score2+s.score3)/3.0;
}
float avg(stu s[]){
    for(int i=0;i<10;i++){
        avg_score1+=s[i].score1;
        avg_score2+=s[i].score2;
        avg_score3+=s[i].score3;
    }
    avg_score1=avg_score1/10.0;
    avg_score2=avg_score2/10.0;
    avg_score3=avg_score3/10.0;
    return 0;
}
int max(stu s[]){
    for(int i=0;i<10;i++){
        if(s[i].score1>max_score1){
            max_score1=s[i].score1;
        }
        if(s[i].score2>max_score2){
            max_score2=s[i].score2;
        }
        if(s[i].score3>max_score3){
            max_score3=s[i].score3;
        }
    }
    return 0;
}
int min(stu s[]){
    for(int i=0;i<10;i++){
        if(s[i].score1<min_score1){
            min_score1=s[i].score1;
        }
        if(s[i].score2<min_score2){
            min_score2=s[i].score2;
        }
        if(s[i].score3<min_score3){
            min_score3=s[i].score3;
        }
    }   
    return 0;
}
int main(){
    stu s[10];
    for(int i=0;i<10;i++){
        cout<<"请输入学生姓名："<<endl;
        cin>>s[i].name;
        cout<<"请输入学生成绩："<<endl;
        cin>>s[i].score1>>s[i].score2>>s[i].score3; 
    }
    avg(s);
    min(s);
    max(s);
    cout<<"n\t"<<"学生姓名\t"<<"score1\t"<<"score2\t"<<"score3\t"<<"average"<<endl;
    for(int i=0;i<10;i++){
        cout<<i+1<<"\t"<<s[i].name<<"\t"<<s[i].score1<<"\t"<<s[i].score2<<"\t"<<s[i].score3<<avg_score(s[i])<<endl;
    }
    cout<<"\t"<<"average\t"<<avg_score1<<"\t"<<avg_score2<<"\t"<<avg_score3<<endl;
    cout<<"min"<<min_score1<<"\t"<<min_score2<<"\t"<<min_score3<<endl;
    cout<<"max"<<max_score1<<"\t"<<max_score2<<"\t"<<max_score3<<endl;
    return 0;
}