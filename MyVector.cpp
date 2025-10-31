#include<iostream>
#include<bits/stdc++.h>


using namespace std ;

template <typename T>

class MyVector{
    T* arr ;

    MyVector(){
        arr = nullptr ;
    }

    MyVector(T arr[]){
        this->arr = new T[sizeof(arr)/sizeof(arr[0])] ;
        
    }
}


int main(){
    return 0 ;
}