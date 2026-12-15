#include<iostream>
#include<bits/stdc++.h>

using namespace std;

struct Node{
  int data;
  struct Node* next;
} *head = nullptr, *temp = nullptr;

void create(int value){
  struct Node *newNode = new struct Node;
  newNode->data = value;
  if (head == nullptr){
    head = newNode;
    head->next = nullptr;
  }
  else{
    temp = head;
    while(temp->next != nullptr){
      temp = temp->next;
    }
    temp->next = newNode;
    newNode->next = nullptr;
  }
}

void display(){
  if (head == nullptr){
    cout << "" << endl;
  }
  else{
    temp = head;
    while(temp->next != nullptr){
      cout << temp->data << " ";
      temp = temp->next;
    }
    cout << temp ->data;
    cout << endl;
  }
}
int main(){
  int t, value;
  cin >> t;
  while(t--){
    cin >> value;
    create(value);
  }
  display();
  return 0;
}
