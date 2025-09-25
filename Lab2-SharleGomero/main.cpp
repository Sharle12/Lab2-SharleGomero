#include <iostream>
using namespace std;
struct Commit {
    int hash;
   string message;
    Commit* next;

    Commit(int h, const string& msg) : hash(h), message(msg), next(nullptr) {}
};
class CommitHistory {
private:
    Commit* head;

public:
    CommitHistory() : head(nullptr) {}

    void commit(const string& message); // append
    void log() const;// display all
    void reset(); // Delete last commit
    static CommitHistory merge(const CommitHistory& branch1, const CommitHistory& branch2); // Join branches according to the parameters set.
    
    ~CommitHistory(); //destructor
    Commit* gitShow(int hash); //
};


void CommitHistory::commit(const string& message) { //append function
    int hash = rand() % 10000; // Simulated hash
    Commit* newNode = new Commit(hash,message); // Create a node that stores the message and the hash value
    if (head==nullptr) { // Head is empty
        head=newNode;
    }
    else{
        Commit* temp = head; //Create a temp to stores head to remember the first element address
        
        while(temp->next != nullptr){
            temp = temp ->next; // Traversing
        }
        temp -> next =newNode; // Append the string in the last node
    }
}

void CommitHistory::log() const { // Print Linked List
    Commit* current = head; // Set the head
        if (current == nullptr) {
            cout << "The list is empty " << endl; //Check if list is empty
            return;
        }

        while (current != nullptr) {
            cout <<current->hash << ", "<< current->message; // Display the hash value of the message.
            if (current->next != nullptr) { //display all commits
                cout << " <- "; // show arrow between commits
            }
            current = current->next; // advance to next node
            }
    cout <<endl;
        }
        
   

void CommitHistory::reset() { //Remove commit at the end
    if (head == nullptr) {
            cout << "No commits to reset." << endl;
            return;
        }

        // If there is only one commit
        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            cout << "Last commit removed." << endl;
            return;
        }

        // Traverse to second-to-last commit
        Commit* current = head;
        while (current->next->next != nullptr) {
            current = current->next;
        }

        // Delete last commit
        delete current->next;
        current->next = nullptr;
 }

CommitHistory CommitHistory::merge(const CommitHistory& branch1, const CommitHistory& branch2) {
 //   Create a new linked list that will have a first branch followed by branch 2.
 //   Create all new nodes so that original branch 1 and branch 2 are not touched.
  //  Display a message "Branches merged.” when done!
  //   Return new branch (linked list)
  
}
//Destructor
CommitHistory::~CommitHistory() {   //  Release all memory
    
    Commit* temp = head; // temp is created to hold temporarily head
               while (temp!= nullptr) {
                   Commit* nextNode = temp->next; //Traverse through all the elements of the linked list
                   delete temp; // Delete memory allocation for that node
                   temp = nextNode;
               }
    head= nullptr; //Set the head as a null pointer.
}
Commit* CommitHistory:: gitShow(int hash){
    Commit* node= head; //
       while (node != nullptr) {
           if (node->hash == hash) {
               cout << node->hash << " " << node->message << endl;
               return node; // return pointer to commit
           }
           node = node->next;
       }
       return nullptr;
}

int main(int argc, const char * argv[]) {
   
        srand(time_t(0)); // For random hash generation

        CommitHistory master;
        master.commit("Initial commit");
        master.commit("Add README");
        master.commit("Implement login system");

        CommitHistory featureBranch;
        featureBranch.commit("Start feature X");
        featureBranch.commit("Fix bug in feature X");

        cout << "\n== Master Branch ==";
        master.log();

        cout << "\n== Feature Branch ==";
        featureBranch.log();

        cout << "\n== Reset last commit on master ==";
        master.reset();
        master.log();

        cout << "\n== Merged History ==";
        CommitHistory merged = CommitHistory::merge(master, featureBranch);
        merged.reset();
        merged.log();


        std::cout << "\n== Master Branch Unchanged after merge==";
        master.log();

        std::cout << "\n== Feature Branch Unchanged after merge==";
        featureBranch.log();

    return 0;
}

