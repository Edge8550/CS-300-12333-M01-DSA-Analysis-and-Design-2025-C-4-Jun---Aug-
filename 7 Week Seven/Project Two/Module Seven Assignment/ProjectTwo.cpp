#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>


using namespace std;

// Node structure for a Binary Search Tree
struct Node {
    struct courseData {
        string courseNumber;
        string courseName;
        vector<string> prerequisite;
    } data;
    Node* left;
    Node* right;
};


// Global 
Node* root = nullptr;
bool exitApp = false;


// Declare functions
void inorderTraversal(Node* root);
void printAllCourses(Node* root);
void checkPrerequisites(Node* root, Node* courseTreeRoot);
Node* searchNode(Node* root, string key);


// Function to create a new Node
Node* createNode(string number, string name, vector<string> prereq) {

    Node* newNode = new Node();
    newNode->data.courseName = name;
    newNode->data.courseNumber = number;
    newNode->data.prerequisite = prereq;
    newNode->left = newNode->right = nullptr;
    return newNode;     
}


// Function to insert a node in the BST
Node* insertNode(Node* root, string number, string name, vector<string> prereq) {

    // If the tree is empty, return a new node
    if (root == nullptr) {
        return createNode(number, name, prereq);
    }

    // Otherwise, recur down the tree comparing based on course number
    if (number < root->data.courseNumber) {
        root->left = insertNode(root->left, number, name, prereq);
    } 
    else if (number > root->data.courseNumber) {
        root->right = insertNode(root->right, number, name, prereq);
    }   

    // return the (unchanged) node pointer
    return root;
}


// Function to search a given key in a given BST
Node* searchNode(Node* root, string key) {

    // Base Cases: root is null or key is present at root
    if (root == nullptr || root->data.courseNumber == key) {
        return root;
    }

    // Key is greater than root's key
    if (root->data.courseNumber < key) {
        return searchNode(root->right, key);
    }

    // Key is smaller than root's key
    return searchNode(root->left, key);
}


static void importFile(string dataFile) { 

    // open file 
    ifstream file(dataFile);

    
    // if file is not open 
    if (!file.is_open()) {
        
        // print error and exit
        cout << "Error cannot open file" << endl;
    }

    else {
        
        cout << "File opened successfully" << endl;

        string csvLine;

        // while not at end of CSV file
        while (getline(file, csvLine)) {

            // create temp vector 
            vector<string> tempVector;
            stringstream ss(csvLine);
            string item;

            // write line to vector 
            while (getline(ss, item, ',')) {
                // Trim whitespace and check if not empty
                if (!item.empty() && item != " ") {
                    tempVector.push_back(item);
                }
}

            // check for course name and number and print error and continue if not correct
            int numSegments = tempVector.size();
            if (numSegments < 2) {
                cout << "Line is not valid, continuing to next line" << endl;
                continue;
            }

            else {
                string number = tempVector.at(0);
                string name = tempVector.at(1);

                vector<string> tempPrereq;

                if (numSegments > 2) {
                    
                    // write any prerequisites to temp vector
                    for (int i = 2; i < numSegments; i++) {
                        if (!tempVector[i].empty()) {
                            tempPrereq.push_back(tempVector[i]);
                        }
                    }
                }

                // write contents of line to BST
                root = insertNode(root, number, name, tempPrereq);
            }
        }

        // Close file
        file.close();

        // should be called once the file is imported 
        if (root == nullptr) {
            cout << "The tree is empty" << endl;
        }
        else {
            checkPrerequisites(root, root);
        }
    }

    cout << "File imported." << endl;

    return;
};  


// Check that all prerequisites have a course
void checkPrerequisites(Node* root, Node* courseTreeRoot) {

    // check if the tree is empty
    if (root == nullptr) {
        return;
    }

    checkPrerequisites(root->left, courseTreeRoot);

    string currentCourse = root->data.courseNumber;

    // for each prerequisite 
    for (int i = 0; i < root->data.prerequisite.size(); ++i) {

        // search the tree for a course with that number
        string prereq = root->data.prerequisite.at(i);

        // remove white space from the prerequisites
        prereq.erase(0, prereq.find_first_not_of(" \t\r\n"));
        prereq.erase(prereq.find_last_not_of(" \t\r\n") +1);

        if (!prereq.empty()) {

            // search for the prerequisites as courses
            Node* found = searchNode(courseTreeRoot, prereq);

            if (found == nullptr) {
                cout << "Warning: " << prereq << " is not found as a valid course (required for " << currentCourse << ")" << endl;
            }
        }
    }

    checkPrerequisites(root->right, courseTreeRoot);
}


// Search for course
void searchCourse(Node* root, string searchCourseNumber) {

    // search tree for user input course number
    Node* found = searchNode(root, searchCourseNumber);

    // if that course does not exists print an error
    if (found == nullptr) {
        cout << searchCourseNumber << " is not found as a valid course" << endl;
        return;
    }

    // otherwise print the course information 
    else {
        cout << found->data.courseNumber << ", " << found->data.courseName;

        for (int i = 0; i < found->data.prerequisite.size(); ++i) {

            cout << ", " << found->data.prerequisite.at(i);
        }

        cout << endl;
    }
}


void printAllCourses(Node* root) {
    if (root == nullptr) {
        cout << "There does not seem to be any data loaded" << endl;
        return;
    }

    inorderTraversal(root);

    return;
}


// Function to do inorder traversal of BST
void inorderTraversal(Node* root) {

    // if root is not null 
    if (root != nullptr) {
        
        // travers the tree to the left
        inorderTraversal(root->left);

        // print the countents of the tree 
        cout << root->data.courseNumber << ", " << root->data.courseName;

        // get the size of the prerequisite vector
        int prerequisiteSize = root->data.prerequisite.size();

        // for each prerequisite in the vector print the prerequisite
        if (prerequisiteSize > 0) {
            for (int i = 0; i < prerequisiteSize; ++i) {
                if (i > 0) cout << ", ";
                    cout << root->data.prerequisite.at(i);
            }
        }
        
        cout << endl;

        inorderTraversal(root->right);
    }
}


void mainMenu(int userInput) {

    // check check for each option and catch errors
    if (userInput == 1) {

        string userFile;
        
        cout << "Please enter the name of the file you want to load: ";

        // get input of the entire line from the user
        cin.ignore();
        getline(cin, userFile);

        // pass user input to import file
        importFile(userFile);

        return;
    }
    else if (userInput == 2) {

        cout << "Here is an alphanumeric list of all courses:" << endl;

        // call print all courses function
        printAllCourses(root);
    }
    else if (userInput == 3) {

        string userNumber;

        cout << "Please enter a course number: ";

        // get user input
        cin >> userNumber;

        // pass user input to the search courses function
        searchCourse(root, userNumber);

        return;
    }
    else if (userInput == 9) {
        
        // set the exit app status to true so loop breaks
        exitApp = true;

        return;
    }
    else {

        // catch wrong input and show error
        cout << "Error " << userInput << " is not a valid option." << endl;

        return;
    }
}


int main() {

    int userInput;

    cout << "Welcome to the course planner." << endl;

    // loop while exit app is false
    while (exitApp != true) {

        // print menu
        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course."<< endl;
        cout << "9. Exit" << endl << endl;

        cout << "What would you like to do? ";

        // get user input
        cin >> userInput;

        // pass user input to menu function
        mainMenu(userInput);
    }

    cout << "Thank you for using the course planner!" << endl;

    return 0;
}