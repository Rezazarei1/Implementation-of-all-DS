#include <iostream>
using namespace std;
template <typename T>
class container{
public:
virtual void push(const T &value)=0;
virtual void pop()=0;
virtual void print()=0;
virtual T top()=0;
virtual bool isfull()=0;
virtual bool isempty()=0;
};
template <typename T>
class stak : public container<T>{
private:
int capacity;
int topindex;
T *data;
public:
stak(int size){
   capacity = size;
   topindex=-1;
   data = new T[capacity];
}
~stak(){
   delete[] data;
}
bool isfull()override{
   return topindex==capacity-1;
}
bool isempty()override{
   return topindex==-1;
}
void push(const T &value)override{
   if(!isfull()){
      data[++topindex]=value;
   }else{
      cout<<"stak is full"<<endl;
   }
}
T top()override{
   if(!isempty()){
   return data[topindex];
}else{
   cout<<"stak is empty"<<endl;
}
}
void pop()override{
   if(!isempty()){
      --topindex;
   }else{
      cout<<"stak is empty"<<endl;
   }
}
void print()override{
   if(isempty){
      cout<<"stak is empty"<<endl;
      return;
   }
   cout<<"stak elements:"<<endl;
   for(int i = 0;i<=topindex;i++){
       
   }
}
};
int main() {
    stak<int> s(5);   

    cout << "Pushing elements..." << endl;
    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Top element: " << s.top() << endl;

    cout << "Popping one element..." << endl;
    s.pop();

    cout << "Top after pop: " << s.top() << endl;

    cout << "Pushing more..." << endl;
    s.push(40);
    s.push(50);
    s.push(60);  

    cout << "Printing stack: " << endl;
    s.print();

    cout << "Popping all elements..." << endl;
    while (!s.isempty()) {
        cout << "Pop: " << s.top() << endl;
        s.pop();
    }

    cout << "Trying to pop from empty stack..." << endl;
    s.pop();

    return 0;
}
