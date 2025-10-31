#include<iostream>

using namespace std ;


struct Node{
    Node* next ;
    int data ; 
    Node(int x){
        next = nullptr ; 
        data = x ;
    }
};

int main(){
    int x ; 
    struct Node* head = nullptr ;
    struct Node* tail = nullptr ; 
    while(cin>>x){
        if(x==-1)break ;
        struct Node* temp = new Node(x) ;
        if(head == nullptr){
            head = temp ;
            tail = temp ;
        }
        else{
            tail->next = temp ;
            tail = tail->next ; 
        }
    }
    struct Node* tempHead = head ;

    while(tempHead != nullptr){
        cout<<"Printing list\n" ;
        cout<<tempHead->data<<endl ;
        tempHead = tempHead->next ;
    }

    return 0 ;
}