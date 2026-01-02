#include <iostream>
using namespace std;
struct node
{
    int data;
    node *next;
};
class stack {
    private :
        node *topp;
    public  :
        stack(){
            topp = NULL;
        }
        ~stack(){
            while (!isempty())
            {
                pop();
            }
            }
        bool isempty(){
            return topp==NULL;
        }
        int pop() {
        if (isempty()) {
            cout << "Stack is empty!" << endl;
            return -1;
        }
            node* temp = topp;
            int value = temp->data;
            topp = topp->next;
              delete temp;
              return value; 
            }
        void push(int value) {
              node* temp = new node;
              temp->data = value;
              temp->next = topp;
              topp = temp;
        }
        int top() {
        if (isempty()) {
             cout << "Stack is empty!" << endl;
             return -1;
        }
             return topp->data;
        }
    };
    int main() {  //test pishnahadi:
    stack s;

    cout << "start :\n";

    cout << "add 10, 20, 30 to stack.\n";
    s.push(10);
    s.push(20);
    s.push(30);

    cout << "front value:" << s.top() << endl; 
    cout << "remove :" << s.pop() << endl;        
    cout << "remove :" << s.pop() << endl;         
    cout << "front value:" << s.top() << endl; 

    cout << "remove :" << s.pop() << endl;         
    cout << "remove :" << s.pop() << endl;         

    cout << "THE END\n";

    return 0;
}

