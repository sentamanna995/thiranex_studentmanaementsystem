#include <iostream>
#include <fstream>
#include<cstring>
#include<conio.h>
using namespace std;

class Student
{
    private:
    int rollno;
    char name[30];
    int marks;
    public:
     Student()
     {
        rollno=0;
        strcpy(name,"");
        marks=0;
     }
     void setdata(){
        cout<<"Enter Roll Number of Student: ";
        cin>>rollno;
        cout<<"Enter Name of Student: ";
        cin.ignore();
       cin.getline(name,30);
        cout<<"Enter Marks of Student: ";
        cin>>marks;
     }
     void displaydata(){
        cout<<"Roll Number of Student is : "<<rollno<<endl;
        cout<<"Name of Student is : "<<name<<endl;
        cout<<"Marks of Student is : "<<marks<<endl;
     }
     int getrollno(){
        return rollno;
     }
};
int main(){
    while(true){
        system("cls");
        int ch;
    cout<<"\n========== Student Management System ==========\n"; 
    cout<<"1. insert Student data\n";
    cout<<"2. display Students data \n";
    cout<<"3. search Student data \n";
    cout<<"4. delete Student data \n";
    cout<<"5. update Student data \n";
    cout<<"6. exit \n";
    cout<<"Enter your choice: ";
    cin>>ch;
    switch(ch){
        case 1:{
            Student s;
            s.setdata();
            ofstream ofst;
            ofst.open("student.txt",ios::app|ios::binary);
            ofst.write((char*)&s,sizeof(s));
            ofst.close();
            cout<<" student data inserted successfully \n";
            cout<<"press any key to continue \n";
            getch();
            break;
             }
             case 2:{
                Student s;
                ifstream ifst;
                ifst.open("student.txt");
                if(!ifst){
                  cout<<"File not found "<<endl;
                  break;
                }
                while(ifst.read((char*)&s,sizeof(s))){
                    s.displaydata();
                }
                ifst.close();
                cout<<"press any key to continue \n";
                  getch();
                  break;
             }
             case 3:{
               int rno;
               cout<<"Enter Roll Number of Student to search: ";
               cin>>rno;
               Student s;
               ifstream ifst;
               ifst.open("student.txt");
               if(!ifst){
                  cout<<"File not found "<<endl;
                  break;
                }
                bool found=false;
                while(ifst.read((char*)&s,sizeof(s))){
                    if(s.getrollno()==rno){
                        s.displaydata();
                        found=true;
                    }
                }
                ifst.close();
                if(found==false){
                 cout<<"student not found \n"; 
                }
                cout<<"press any key to continue \n";
                  getch();
                  break;
             }
             case 4:{
               int rno;
               cout<<"Enter Roll Number of Student to delete: ";  
               cin>>rno;
               Student s;
               ifstream ifst;
               ifst.open("student.txt");
               ofstream ofst;
               ofst.open("temp.txt",ios::app|ios::binary);
               if(!ifst){
                  cout<<"File not found "<<endl;
                  break;
                }
                bool found=false;
                while(ifst.read((char*)&s,sizeof(s))){
                    if(s.getrollno()!=rno){
                         ofst.write((char*)&s,sizeof(s));
                    }
                    else{
                        found=true;
                    }
                }
                ifst.close();
                ofst.close();
                remove("student.txt");
                rename("temp.txt","student.txt");
                if(found==false){
                 cout<<"student not found \n"; 
                }
                else{
                    cout<<"student data deleted successfully \n";
                }
                cout<<"press any key to continue \n";
                  getch();
                  break;
             }
             case 5:{
               int rno;
               cout<<"Enter Roll Number of Student to update: ";  
               cin>>rno;
               Student s;
               ifstream ifst;
               ifst.open("student.txt");
               ofstream ofst;
               ofst.open("temp.txt",ios::app|ios::binary);
               if(!ifst){
                  cout<<"File not found "<<endl;
                  break;
                }
                bool found=false;
                while(ifst.read((char*)&s,sizeof(s))){
                    if(s.getrollno()==rno){
                     cout<<"Enter new data for student \n";
                     s.setdata();
                     found=true;
                    }
                    ofst.write((char*)&s,sizeof(s));
                }
                ifst.close();
                ofst.close();
                remove("student.txt");
                rename("temp.txt","student.txt");
                if(found==false){
                 cout<<"student not found \n"; 
                }
                else{
                    cout<<"student data updated successfully \n";
                }
                cout<<"press any key to continue \n";
                  getch();
                  break;
             }
             case 6:{
               cout<<"thank you for using our system \n";
               cout<<"press any key to continue \n";
                  getch();
                  exit(0);
                  break;
             }
               default:{
                  cout<<"Invalid choice \n";
                  cout<<"press any key to continue \n";
                     getch();
                     break;
               }
    }

    }


    return 0;
}