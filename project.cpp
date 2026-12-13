#include <iostream>
#include <string>
#include <time.h>
#include <stdint.h>

using namespace std;

//function to make hashes based on cms id of student and cnic of visitor

string hash_maker(string cms , string cnic , string student_name , string guest_name){

    string a= cms;
    char b= toupper((unsigned char)student_name[0]);
    char c= toupper((unsigned char)guest_name[0]);
    string d=cnic.substr(cnic.length()-6);

    string hash=string(1,b)+cms+string(1,c)+d;

    return hash;

}


struct registeration{


    string name;
    int cms;
    string password;
};

int data(){

    string cms;
    string cnic;
    string student_name;
    string guest_name;

    cout <<"enter the cms of student:";
    cin >> cms;

        if(cms.length()!=6){
            cout <<"the cnic must contains 6 digits without hash"<<"\n"<<"enter the cms of guest:";
            cin >> cms;
    }

        else{
            cout <<"enter the name of student:";
            getline(cin , student_name);
            cin.ignore(1000);}
    
            // guest data
    cout <<"enter the cnic of guest:";
    cin >> cnic;

        if(cnic.length()!=13){
            cout <<"the cnic must contains 13 digits without hash"<<"\n"<<"enter the cnic of guest:";
            cin >> cnic;
    }
        else{
            cout <<"enter the name of guest:";
            getline(cin , guest_name);
            cin.ignore(1000);}

}