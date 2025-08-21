
#include <iostream>

using namespace std;
const int maxSpecialization = 20;
const int maxQueue = 5;

struct hospitalQueue{

    string names[maxQueue];
    int status[maxQueue];
    int len;
    int spec;

    hospitalQueue() {
        len = 0;
        spec = -1;
    }

    hospitalQueue(int _spec) {
        len = 0;
        spec = _spec;

    }



    bool addEnd(string name, int st){
        if(len == maxQueue)
            return false;
        names[len] = name, status[len] = st, ++len;
        return true;
    }

    bool addFront(string name, int st){
        if(len == maxQueue)
            return false;
        //shift right
        for(int i = len-1; i >= 0; i--) {
            names[i+1] = names[i];
            status[i+1] = status[i];
        }
        names[0] = name, status[0] = st, ++len;
        return true;
    }

    void removeFront() {
        if(len == 0) {
            cout<<"No patients at the moment. Have rest, Dr\n";
            return;
        }

        cout<<names[0]<<" please go with the Dr\n";

        //shift left

        for(int i = 1; i < len; i ++) {
            names[i-1] = names[i];
            status[i-1] = status[i];

        }
        len--;
    }


    void print(){
        if(len == 0)
            return;
        cout<<"\nThere are "<<len<<" patients in specialaization "<<spec<< "\n";
        for(int i = 0; i < len; i++) {
            cout<<names[i]<<" ";
            if(status[i] == 0)
                cout<<"Regular";
            else
                cout<<"Urgent";
            cout<<"\n";

        }

    }

};


struct hospitalSystem{

    hospitalQueue queues[maxSpecialization+1];



    hospitalSystem() {
    for(int i = 0; i < maxSpecialization; i++)
        queues[i] = hospitalQueue(i);
    }


    void run() {
        int flag = -1;

        while(flag == -1) {

            int choice = menu();

            if(choice == 1)
                addNewPatient();
            else if (choice == 2)
                printAllPatients();
            else if (choice == 3)
                getNextPatient();
            else if (choice == 4) {
                flag = 1;
            }
            else {

                cout<< "Invalid input, try again!";
            }

        }


    }


    int menu() {

        cout<<"\nEnter your choice:";
        cout<<"\n1) Add new patient";
        cout<<"\n2) Print all patients";
        cout<<"\n3) Get next patient";
        cout<<"\n4) Exit\n";

        int choice;
        cin>>choice;
        return choice;
    }


    bool addNewPatient() {

        cout<<"Enter specialization, name, status: ";
        string name;
        int status;
        int spec;
        cin>> spec>> name >> status;
        bool av;
        if(status == 1) {
            av = queues[spec].addFront(name, status);

        }
        else {
            av = queues[spec].addEnd(name, status);
        }
        if(av == false) {
            cout<<"Sorry we can't add more patients for this specialization\n";
            return false;
        }
        return true;
    }


    void printAllPatients() {
        cout<<"\n***************************************\n";
        for(int spec = 0; spec < maxSpecialization; ++spec) {
            queues[spec].print();
        }


    }

    void getNextPatient() {

        int spec;
        cout<< "Enter specialization: ";
        cin>> spec;
        queues[spec].removeFront();

    }


};


int main()
{

    hospitalSystem q = hospitalSystem();
    q.run();
   return 0;
}


