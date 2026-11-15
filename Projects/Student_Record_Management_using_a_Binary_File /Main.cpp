#include <iostream>
#include<fstream>
using namespace std;
struct student 
{
    int rollno;
    char name[30];
    int marks;
};
void AddData();
void DisplayData();
void ModifyData();
void DeleteData();
void HighestMarks();
void Search();
void Exist();
int main()
{
while (1)
{
    char ch;
    cout<<"1:Add Student data\n";
    cout<<"2:Display Student data \n";
    cout<<"3:Modify Student data\n";
    cout<<"4:Delete Student data\n";
    cout<<"5: Display student data with highest marks\n";
    cout<<"6:Search a Student\n";
    cout<<"7:Exist\n";
    cin>>ch;
    switch (ch){
        case'1':
    AddData();
    break;
     case '2':
     DisplayData();
     break;
case '3':
 ModifyData();
 break;
case '4':
 DeleteData();
 break;
case '5':
 HighestMarks();
 break;
case '6':
 Search();
 break;
case '7':
break;
default:
cout<<"You entered the wrong option";
return 0;
}
}
}
void AddData()
{
    student s;
    ofstream ofs ("Student.file",ios_base::app);
    cout<<"The rollno of the student:\n";
    cin>>s.rollno;
 cout<<"The name of the student:\n";
 cin>>s.name;
  cout<<"The marks of the student:\n";
  cin>>s.marks;
   ofs.write (reinterpret_cast<char*>(&s),sizeof(s));
  ofs.close();
}
void DisplayData()
{
student s;
ifstream ifs ("Student.file",ios_base::app);
    while(ifs.read(reinterpret_cast<char*>(&s),sizeof(s)))
    {
        cout<<"The rollno of the student :\n"<<s.rollno;
         cout<<"The name of the student :\n"<<s.name;
          cout<<"The marks of the student :\n"<<s.marks;
    }
    ifs.close();
}
void ModifyData()
{
student s;
int r;
cout<<"The rollno you want to modify:\n";
cin>>r;
ifstream ifs ("Student.file");
ofstream ofs ("Temp.file");
while(ifs.read(reinterpret_cast<char*>(&s),sizeof(s)))
{
if (s.rollno==r)
{
    cout<<"Enter new data\n";
    cout<<"The new name of the student is \n:";
    cin>>s.name;
    cout<<"The new marks of the student is \n:";
    cin>>s.marks;
}
 ofs.write(reinterpret_cast<char*>(&s),sizeof(s));
}
ifs.close();
ofs.close();
//copy back from student.file to temp.file 
ifstream ifs2 ("Temp.file");
ofstream ofs2 ("Student.file");
while(ifs2.read(reinterpret_cast<char*>(&s),sizeof(s)))
{
 ofs2.write(reinterpret_cast<char*>(&s),sizeof(s));
}
ifs2.close();
ofs2.close();
}
void DeleteData()
{
    student s;
    int r;
    int n=0;
    cout<<"The rollno you want to delete:\n";
    cin>>r;
    ifstream ifs ("Student.file");
ofstream ofs ("Temp.file");
while(ifs.read(reinterpret_cast<char*>(&s),sizeof(s)))
   { 
    if (s.rollno!=r)
   {
 ofs.write(reinterpret_cast<char*>(&s),sizeof(s));
 n++;
}
   }
ifs.close();
ofs.close();
//copy back from student.file to temp.file 
if (n!=0)
{
ifstream ifs2 ("Temp.file");
ofstream ofs2 ("Student.file");
while(ifs2.read(reinterpret_cast<char*>(&s),sizeof(s)))
{
 ofs2.write(reinterpret_cast<char*>(&s),sizeof(s));
}
ifs2.close();
ofs2.close();
}
else
 cout<<"Rollno you entered does not exist";
}
void HighestMarks()
{
    student s;
    int count=0;
    ifstream ifs ("Student.file");
while(ifs.read(reinterpret_cast<char*>(&s),sizeof(s)))
{
    count++;
}
ifs.close();
student s2[count];
int i=0;
ifstream ifs2 ("Student.file");
while(ifs2.read(reinterpret_cast<char*>(&s2[i]),sizeof(s2[i])))
{
    i++;
}
ifs2.close();
int high=s2[0].marks;
int loc=0;
for(i=1;i<count;i++) {
if (s2[i].marks>high)
{
    high=s2[i].marks;
    loc=i;
}
}
cout<<"Student name is\n"<<s2[loc].name;
cout<<"Student rollno is:\n"<<s2[loc].rollno;
cout<<"Student  marks is:\n"<<s2[loc].marks;
}
void Search()
{
student s;
int r;
cout<<"The rollno you want to search:\n";
cin>>r;
ifstream ifs ("Student.file");
while(ifs.read(reinterpret_cast<char*>(&s),sizeof(s)))
{
if (s.rollno==r)
{
    cout<<"Student name is :\n"<<s.name;
    cout<<"student marks is:\n"<<s.marks;
}
}
ifs.close();
}
