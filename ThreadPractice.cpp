#include<iostream>
#include<thread>
using namespace std ;


void printNum(){
    int x = 1 ; 
    while(x<11){
        cout<<x<<" " ;
        x++ ;
    }

    cout<<'\n' ;
}

int main(){


   thread t1(printNum) ;
    thread t2(printNum) ;

    t1.join() ;
    t2.join() ;

    

    return 0 ;
}