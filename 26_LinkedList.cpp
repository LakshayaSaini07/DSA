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
    Node* head;
    Node* tail;
public :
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

    void push_back(int val){
        Node* newNode = new Node(val);

        if (head == NULL){
            Node* newNode = new Node(val);
        }else {
            tail -> next = newNode;
            tail = newNode;
        }
    }

    void printLL(){
        Node* temp = head;

        while(temp != NULL){
           cout << temp -> data << "->";
           temp = temp -> next ;
        } 
        cout << "NULL\n";
    }

    void insert(int val , int pos) {
        Node* newNode = new Node(val);

        Node* temp = head;
        for(int i = 0 ; i<pos-1 ; i++ ){
            if(temp == NULL){
                cout << "Position is invalid \n";
                return;
            }
            temp = temp->next;
        }

        newNode -> next = temp -> next ;
        temp-> next = newNode ;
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

    void pop_back() {
        if (head == NULL) {
            cout << "LL is empty \n";
            return;
        }

        if (head == tail) {
            delete head;
            head = tail = NULL;
            return;
        }

        Node* temp = head;
        while (temp->next != tail) {
            temp = temp->next;
        }

        delete tail;
        tail = temp;
        tail->next = NULL;
    }


    int helper(Node* head , int key){
        if(head == NULL){
            return -1;
        }
        if(head -> data == key){
            return 0;
        }
        int idx = helper(head -> next , key);
        if(idx == -1){
            return -1;
        }

        return idx + 1;
    }


    int SearchRec(int key){
        return helper(head , key);
    }

    void reverse(){
        Node* curr = head ;
        Node* prev = NULL;

        while(curr != NULL){
            Node* next = curr->next;
            curr -> next = prev;
            
            prev = curr;
            curr = next;
        }
        head = prev ;
    }

    int getsize(){
        int sz = 0 ;
        Node* temp = head ;

        while (temp != NULL){
            temp = temp ->next;
            sz++;
        }

        return sz;

    }

    void removeNth(int n){  //O(1)
        Node* prev = head;
        int size = getsize();
        for(int i = 1 ; i < (size-n) ; i++){
            prev = prev -> next;
        }

        Node* toDel = prev -> next;
        cout << "Going to delete : " << toDel -> data << endl;
        prev -> next = prev -> next -> next ;
    }
};

int main(){
    List l1;

    l1.push_front(3);
    l1.push_front(2);
    l1.push_front(1);

    l1.push_back(4);
    l1.push_back(5);

    // l1.printLL();

    // l1.insert(100,2);
    // l1.printLL();

    // l1.printLL();

    // l1.pop_back();
    // l1.printLL();

    // cout << l1.SearchRec(100);

    l1.printLL();
    l1.reverse();
    l1.printLL();

    l1.removeNth(2);
    l1.printLL();
    return 0 ;
}