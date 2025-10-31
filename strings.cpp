#include<iostream>
#include<bits/stdc++.h>
using namespace std ;

class MyString{
    char *ch = nullptr;
    int len ;
    void strcpy(char* str1 , const char* str2){
        int len = strlen(str2) ;
        while(len--){
            *str1 = *str2 ;
            str2 = str2+1 ; 
            str1 = str1+1 ;  
        }
    }
    int strlen(const char* str){
        int len = 0 ; 
        const char* temp = str ;

        while(*temp != '\0'){
            len++ ;
            temp = temp+1 ; 
        }

        return len ;
    }
public :
    MyString(const char* ch){
        this->ch = new char[strlen(ch)+1] ;
        strcpy(this->ch , ch) ;
        len =  strlen(ch);

    }

    MyString operator= (const MyString& str){
        this->ch = new char[str.len+1] ;
        strcpy(this->ch , str.ch) ;
        this->len = strlen(this->ch) ;
        return *this ; 

    }

    friend ostream& operator<< (ostream& cout ,const  MyString& str) ;
};
ostream& operator<<(ostream& os ,const  MyString& str){
    os<<str.ch ; 
    return os ;
}


int main(){
    MyString str = "Hello" ; 
    MyString* str2 = &str ;
    cout<<str ;
    cout<<*str2 ;
    return 0 ;
}