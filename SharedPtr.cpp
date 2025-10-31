#include<iostream>


template<typename T>
class SharedPtr {
    T* ptr ;
    int ref_count = 0 ;
    public:
    SharedPtr(T* p = nullptr) : ptr(p), ref_count(ref_count + 1) {}
    SharedPtr(const SharedPtr<T>& sp){
        ptr = sp.ptr ;
        ref_count = sp.ref_count + 1 ;
    }

    void operator=(const SharedPtr<T>& sp){
        if(this != &sp){
            ref_count-- ;
            if(ref_count == 0){
                delete ptr ;
            }
            ptr = sp.ptr ;
            ref_count = sp.ref_count + 1 ;
        }
    }
    ~SharedPtr(){
        ref_count-- ;
        if(ref_count == 0){
            delete ptr ;
        }
    }

    T& operator*(){
        return *ptr ;
    }
};

int main(){
    SharedPtr<int> sp1(new int(10)) ;
    SharedPtr<int> sp2 = sp1 ;
    SharedPtr<int> sp3(sp2) ;
    std::cout << *sp2 << std::endl ;
    std::cout << *sp3 << std::endl ;
    


    return 0 ;
}