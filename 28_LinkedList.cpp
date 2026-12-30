#include <iostream>
#include <list>
#include <iterator>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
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
        Node* current = head;
        while(current != NULL){
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    void push_front(int val){
        Node* newNode = new Node(val);

        if(head == NULL){
            head = tail = newNode;
        }else{
            newNode->next = head;
            head = newNode;
        }
    }

    void push_back(int val){
        Node* newNode = new Node(val);

        if(head == NULL){
            head = tail = newNode;
        }else{
            tail->next = newNode;
            tail = newNode;
        }
    }
};

void printList(Node* head){
    Node* current = head;
    while(current != NULL){
        cout << current->data << "->";
        current = current->next;
    }
    cout << "NULL" << endl;
}

Node* splitAtMid(Node* head){
    Node* slow = head;
    Node* fast = head;
    Node* prev = NULL;

    while(fast != NULL && fast -> next != NULL){
        prev = slow ;
        slow = slow -> next ;
        fast = fast -> next -> next;
    }

    if(prev != NULL){
        prev -> next = NULL ; // split at middle
    }

    return slow ; // rightHead
}

Node* merge(Node* left , Node* right){
    List ans;
    Node* i = left;
    Node* j = right;
    while(i != NULL && j != NULL){
        if(i -> data <= j-> data){
            ans.push_back(i->data);
            i = i->next;
        }else{
            ans.push_back(j->data);
            j= j->next;
        }
    }

    while (i != NULL){
        ans.push_back(i->data);
        i = i->next;
    }

    while (j != NULL){
        ans.push_back(j->data);
        j = j->next;
    }

    return ans.head;
}

Node* mergeSort(Node* head){
    if(head == NULL || head -> next == NULL){
        return head;
    }

    Node* rightHead = splitAtMid(head);

    Node* left = mergeSort(head); //lefthead
    Node* right = mergeSort(rightHead); //righthead

    return merge(left , right); //head of sorted LL
}

Node* reverse(Node* head){
    Node* prev = NULL;
    Node* curr = head;
    Node* next = NULL;

    while(curr != NULL){
        next = curr->next;
        curr->next = prev;

        prev = curr;
        curr = next;

        return prev;
    }
}

Node* zigZagLL(Node* head){

    Node* rightHead = splitAtMid(head);
    Node* rightHeadRev = reverse(rightHead);


    // alternate merging : 1st head = head / 2nd head = righthead
    Node* left = head;
    Node* right = rightHeadRev;
    Node* tail = right;

    while(left != NULL && right != NULL){
        Node* nextLeft = left -> next;
        Node* nextRight = right -> next;

        left -> next = right ;
        right -> next = nextLeft;

        tail = right;

        left = nextLeft;
        right = nextRight;
    }

    if(right != NULL){
        tail -> next = right ;
    }

    return head;
}

int main(){
    List ll;
    ll.push_front(2);
    ll.push_front(3);

    ll.push_back(4);
    ll.push_back(1);

    // printList(ll);

    // cout << ll.size() << endl;

    // cout << "head = " << ll.front() << endl;
    // cout << "tail = " << ll.back() << endl;

    // ll.pop_front();
    // ll.pop_back();
    // printList(ll);

    // ll.head = mergeSort(ll.head);
    printList(ll.head);

    ll.head = zigZagLL(ll.head);
    printList(ll.head);
    return 0;
}