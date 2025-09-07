#include <iostream>
#include <string>
using namespace std;

const int MAXB=100;
const int MAXU=50;

class Book{
public:
 string title,auth,isbn;
 bool ok;
 Book(){title="";auth="";isbn="";ok=true;}
 void showBook(){
   cout<<"Title:"<<title<<" Author:"<<auth<<" ISBN:"<<isbn<<" Status:"<<(ok?"Avail":"Taken")<<"\n";
 }
};

class User{
public:
 string id,name,br;
 User(){id="";name="";br="";}
 void showUser(){
   cout<<"ID:"<<id<<" Name:"<<name<<" Borrowed:"<<(br==""?"None":br)<<"\n";
 }
};

class Library{
public:
 Book bks[MAXB];
 User us[MAXU];
 int bc,uc;
 Library(){bc=0;uc=0;}

 void addBook(){
   if(bc<MAXB){
     cout<<"Enter title:";cin.ignore();getline(cin,bks[bc].title);
     cout<<"Enter author:";getline(cin,bks[bc].auth);
     cout<<"Enter isbn:";getline(cin,bks[bc].isbn);
     bks[bc].ok=true; bc++;
     cout<<"Book Added\n";
   } else cout<<"Full\n";
 }

 void addUser(){
   if(uc<MAXU){
     cout<<"Enter id:";cin>>us[uc].id;
     cin.ignore();
     cout<<"Enter name:";getline(cin,us[uc].name);
     us[uc].br="";
     uc++;
     cout<<"User added\n";
   } else cout<<"Full\n";
 }

 void showBooks(){
   cout<<"--Books--\n";
   for(int i=0;i<bc;i++) bks[i].showBook();
 }

 void showUsers(){
   cout<<"--Users--\n";
   for(int i=0;i<uc;i++) us[i].showUser();
 }

 void borrowBook(){
   string is,u; cout<<"isbn:";cin>>is; cout<<"UserID:";cin>>u;
   for(int i=0;i<bc;i++){
     if(bks[i].isbn==is && bks[i].ok){
       for(int j=0;j<uc;j++){
         if(us[j].id==u){
           bks[i].ok=false; us[j].br=is;
           cout<<us[j].name<<" Borrowed "<<bks[i].title<<"\n";return;
         }
       }
     }
   }
   cout<<"Fail Borrow\n";
 }

 void returnBook(){
   string is,u; cout<<"isbn:";cin>>is; cout<<"UserID:";cin>>u;
   for(int j=0;j<uc;j++){
     if(us[j].id==u && us[j].br==is){
       us[j].br="";
       for(int i=0;i<bc;i++){
         if(bks[i].isbn==is){bks[i].ok=true; cout<<us[j].name<<" Returned "<<bks[i].title<<"\n";return;}
       }
     }
   }
   cout<<"Fail return\n";
 }
};

int main(){
 Library lib; int ch;
 do{
   cout<<"\n--Library Menu--\n";
   cout<<"1 Add book\n2 Add user\n3 Show books\n4 Showusers\n5 Borrow\n6 Return\n0 Exit\n";
   cout<<"choice:";cin>>ch;
   switch(ch){
     case 1: lib.addBook(); break;
     case 2: lib.addUser(); break;
     case 3: lib.showBooks(); break;
     case 4: lib.showUsers(); break;
     case 5: lib.borrowBook(); break;
     case 6: lib.returnBook(); break;
     case 0: cout<<"Exiting program...\n"; break;
     default: cout<<"Invalid choice.\n";
   }
 }while(ch!=0);
 return 0;
}
