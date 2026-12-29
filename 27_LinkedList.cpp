#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val){
        data = val;
        next = NULL;
    }

    ~Node() {
        if(next != NULL) {
            delete next;
            next = NULL;
        }
    }
};

class List {
public:
    Node* head;
    Node* tail;
    List(){
        head = NULL;
        tail = NULL;
    }

    ~List(){
        if(head != NULL) {
            delete head;
        }
    }

    void push_front(int val){
        Node* newNode = new Node(val);

        if(head == NULL){
            head = tail = newNode;
        }else{
            newNode -> next = head;
            head = newNode;
        }
    }

    void pop_front() {
        if (head == NULL){
            cout << "LL is empty \n";
            return ;
        }
        Node* temp = head;
        head = head -> next ;
        temp -> next = NULL ;
        delete temp;

        if (head == NULL) {
            tail = NULL;
        }
    }
};
    
void printLL(Node* head){
        Node* temp = head;

        while(temp != NULL){
           cout << temp -> data << "->";
           temp = temp -> next ;
        } 
        cout << "NULL\n";
};

bool isCycle(Node* head){
    Node* slow = head;
    Node* fast = head;

    while(fast != NULL && fast->next != NULL){
        slow = slow-> next;
        fast = fast -> next -> next; 

        if(slow == fast){
            cout << "Cycle Exists \n" ;
            return true;
        }
    }
    cout << "Cycle doesn't exist" ;
    return false;
}

void removeCycle(Node* head){
    Node* slow = head;
    Node* fast = head;

    while(fast != NULL && fast->next != NULL){
        slow = slow->next;
        fast = fast -> next -> next; 

        if(slow == fast){
            cout << "Cycle Exists" ;
            bool isCycle = true;
            break;
        }
    }
    if(!isCycle){
        cout << "Cycle doesn't exist\n";
        return;
    }

    slow = head;
    if(slow == fast){ //special case : when tail -> head
        while(fast -> next != slow){
            fast = fast ->next;
        }
        fast -> next = NULL ; // remove cycle
    }else {
        Node* prev = fast;
        while(slow != fast){
            slow = slow->next;
            prev = fast;
            fast = fast -> next;
        }
        prev -> next = NULL; // remove cycle
    }
}
int main(){
    List l1;
    l1.push_front(4);
    l1.push_front(3);
    l1.push_front(2);
    l1.push_front(1);
    l1.tail -> next = l1.head;


    // isCycle(l1.head);

    removeCycle(l1.head);
    printLL(l1.head);
    return 0;
}
