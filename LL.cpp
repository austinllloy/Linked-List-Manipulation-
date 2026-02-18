 
#include "LL.h"
#include <string>
#include <cstdlib>

template <class T>
LL<T>::LL()
{
  head = nullptr; //set head to null
  tail = nullptr; //set the tail to null

    
}

template <class T>
LL<T>::LL(const LL<T>& copy)
{
head = nullptr;
tail = nullptr;

Node* temp = copy.head;  //being temp at the head of list

while (temp != nullptr) { //we traverse the list

    push_back(temp->data); //copy nodes data
    temp = temp->next; //next node


}
}

template <class T>
const LL<T>& LL<T>::operator=(const LL<T>& rhs)
{
    if (this == &rhs) {    
        return *this;
    }

    while (!isEmpty()) {
        pop_front(); //delete the front node

        
    }

    Node* temp = rhs.head;   //create temp to start at head




    while (temp) {
        push_back(temp->data) ;  //add data to end of the list
        temp = temp->next; //next node
    }
    return *this; //return updated list 

}

template <class T>
LL<T>::~LL()
{
 while (!isEmpty()) {  //empty list
pop_front(); //pop the front 



 }
}

template <class T>
void LL<T>::push_front(const T& item)
{
   Node* temp = new Node(item); //create new node with given data item

    if (isEmpty())
    {
    head = tail = temp;  //new node become head and tail

        
    }
    else
    {
        temp->next = head;  //set the node next to temp to be head
        head->prev = temp;  //prev head to be temp node
        head = temp;  //head for push 

    }
}

template <class T>
void LL<T>::push_back(const T& item)
{
    Node* temp = new Node(item);

    if (isEmpty())
    {
     head = tail = temp;  //set head tail to temp as well
        
    }
    else
    {
        tail->next = temp;  //node after tail is temp
        temp->prev = tail;  //node before temp is tail
        tail = temp;     //pushed new node and set temp to be the new tail of the list

    }
}

template <class T>
void LL<T>::pop_front()
{
   if (isEmpty())

        return;

    Node* temp = head;  // new node to be the head

    if (head == tail)  //if only one node in the list
    {
       head = tail = nullptr;
    }
    else
    {
        head = head->next;  //set head to the next node after head
        head->prev = nullptr;  //nothing before the head
    }

    delete temp;  //deallocate the temp node 
}

template <class T>
void LL<T>::pop_back()
{
 if (isEmpty())
        return;

    Node* temp = tail; //new node to be tail

    if (head == tail)
    {
     head = tail = nullptr;
    }
    else
    {
        tail = tail->prev;  //prev node from old tail 
        tail->next = nullptr;  //new tail next to have no allocated nodes
    }

    delete temp; //deallocate the old tail from list
}

template <class T>
void LL<T>::removeNode(LL<T>::Iterator& it)
{
 if (it.current == nullptr)
        return;

    Node* temp = it.current;   //node for iterating the list 

    if (temp == head && temp == tail) // if list has exactly one node
    {
          head  = nullptr;  //set to null 
        tail = nullptr;
        it.current = nullptr;
    }
    else if (temp == head) // if at head
    {
        head = head->next;
        head->prev = nullptr;
        it.current = head;
    }
    else if (temp== tail)  //if at tail
    {
        tail = tail->prev;
        tail->next = nullptr;
        it.current = tail;
    }
    else
    {
        temp->prev->next = temp->next;  //prev node points to the node after temp
        temp->next->prev = temp->prev;
        it.current = temp->next;    //nodes point to correct node for after deletion 
    }

    delete temp;
}

template <class T>
void LL<T>::insertNode(const LL<T>::Iterator& it, const T& item)
{
  if (it.current == nullptr)
        return;

    Node* temp1 = new Node(item); //create new node with given item data
    Node* temp2 = it.current; //temp 2 to be iterator node

    temp1->prev = temp2; //new node with the item
    temp1->next = temp2->next; //points to iterator node

    if (temp2->next != nullptr) //if not the tail 
        temp2->next->prev = temp1;
    else
        tail = temp1;

    temp2->next = temp1;  //set the current to point to new node
}

template <class T>
void LL<T>::swap(LL<T>::Iterator& i, LL<T>::Iterator& j)
{
	  if (i.current == nullptr || j.current == nullptr || i.current == j.current)
        return;                     //either is null or the same

    Node* Node1 = i.current;
    Node* Node2 = j.current;

    // see if nodde 1 comes before node 2
    if (Node2->prev == Node1 || Node2->next == Node1)
    {
        Node* temp = Node1;
        Node1 = Node2;
        Node2 = temp;
        
    }

    Node* Node1Prev = Node1->prev;   //save node1's prev node
    Node* Node1Next = Node1->next; //save nodes1's next node

    Node* Node2Prev = Node2->prev; //save node2's prev node
    Node* Node2Next = Node2->next; //save node2s next node

   if (Node1Next == Node2)
{
    if (Node1Prev) Node1Prev->next = Node2;//link prev node of node1 to node2
    else head = Node2; //if node1 was head, update new head

    if (Node2Next) Node2Next->prev = Node1;
    else tail = Node1;

    Node2->prev = Node1Prev; //prev pointer of node 2 updated
    Node2->next = Node1;
    Node1->prev = Node2; //node 1 point back to node 2
    Node1->next = Node2Next; //update node 1 next 
}
// Check if Node 2 is before Node 1
else if (Node2Next == Node1)
{
    if (Node2Prev) Node2Prev->next = Node1;
    else head = Node1;

    if (Node1Next) Node1Next->prev = Node2;
    else tail = Node2;

    Node1->prev = Node2Prev; 
    Node1->next = Node2;
    Node2->prev = Node1;
    Node2->next = Node1Next;
}
    else // checking each node to see if not together
    {
       if (Node1Prev) Node1Prev->next = Node2;
     
        if (Node2Prev) Node2Prev->next = Node1;
      
        // Swap next nodes
        if (Node1Next) Node1Next->prev = Node2;
       
        if (Node2Next) Node2Next->prev = Node1;
       
        //swap node 1 and node 2 pointers
        Node* tmpPrev = Node1->prev;  //store node
        Node* tmpNext = Node1->next; //store node
        Node1->prev = Node2->prev;
        Node1->next = Node2->next;
        Node2->prev = tmpPrev;
        Node2->next = tmpNext;
    }

    // Update head and tail  if needed
    if (head == Node1) head = Node2;
    else if (head == Node2) head = Node1;

    if (tail == Node1) tail = Node2;
    else if (tail == Node2) tail = Node1;

    // swap the iterators
    Node* tempIter = i.current; //holds i.curr
    i.current = j.current;
    j.current = tempIter;
}

template class LL<int>;
template class LL<std::string>;
