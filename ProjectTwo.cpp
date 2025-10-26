//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Mehdi Salhi
// Course      : CS-300
// Description : Advising Assistance Program using Binary Search Tree
//               Loads course data from CSV file and provides menu-driven
//               interface to display courses and prerequisites
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

//============================================================================
// Course Structure
//============================================================================

/**
 * Structure to hold course information including course ID, title,
 * and a vector of prerequisite course IDs
 */
struct Course {
    string courseId;              // Unique course identifier (e.g., CSCI101)
    string courseTitle;           // Full course name
    vector<string> prerequisites; // List of prerequisite course IDs

    // Default constructor
    Course() {}
};

//============================================================================
// Binary Search Tree Node Structure
//============================================================================

/**
 * Internal structure for Binary Search Tree nodes
 * Each node contains a course and pointers to left and right children
 */
struct Node {
    Course course;     // Course data stored in this node
    Node* left;        // Pointer to left child (smaller course IDs)
    Node* right;       // Pointer to right child (larger course IDs)

    // Constructor initializes node with a course
    Node(Course aCourse) : course(aCourse), left(nullptr), right(nullptr) {}
};

//============================================================================
// Binary Search Tree Class
//============================================================================

/**
 * Binary Search Tree class for managing courses
 * Provides methods to insert, search, and display courses in order
 */
class BinarySearchTree {

private:
    Node* root;  // Root node of the tree

    /**
     * Private helper method to recursively insert a course into the tree
     *
     * @param node Current node in the traversal
     * @param course Course to be inserted
     * @return Node pointer after insertion
     */
    Node* insert(Node* node, Course course);

    /**
     * Private helper method to perform in-order traversal
     * Prints courses in alphanumeric order (left subtree, root, right subtree)
     *
     * @param node Current node in the traversal
     */
    void inOrder(Node* node);

    /**
     * Private helper method to recursively search for a course
     *
     * @param node Current node in the traversal
     * @param courseId Course ID to search for
     * @return Course object if found, empty course otherwise
     */
    Course search(Node* node, string courseId);

    /**
     * Private helper method to recursively delete all nodes (destructor helper)
     *
     * @param node Current node to delete
     */
    void destroyTree(Node* node);

public:
    // Constructor
    BinarySearchTree();

    // Destructor
    virtual ~BinarySearchTree();

    /**
     * Public method to insert a course into the tree
     *
     * @param course Course to be inserted
     */
    void Insert(Course course);

    /**
     * Public method to search for a course by ID
     *
     * @param courseId Course ID to search for
     * @return Course object if found, empty course otherwise
     */
    Course Search(string courseId);

    /**
     * Public method to print all courses in alphanumeric order
     */
    void PrintCourseList();
};

//============================================================================
// Binary Search Tree Implementation
//============================================================================

/**
 * Default constructor - initializes empty tree
 */
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

/**
 * Destructor - cleans up all allocated memory
 */
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

/**
 * Recursively delete all nodes in the tree
 */
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

/**
 * Insert a course into the tree (public interface)
 */
void BinarySearchTree::Insert(Course course) {
    root = insert(root, course);
}

/**
 * Private recursive insert method
 * Compares course IDs to determine placement in tree
 */
Node* BinarySearchTree::insert(Node* node, Course course) {
    // If node is null, create new node here
    if (node == nullptr) {
        return new Node(course);
    }

    // Compare course IDs to determine left or right placement
    if (course.courseId < node->course.courseId) {
        // Insert in left subtree (smaller course ID)
        node->left = insert(node->left, course);
    }
    else if (course.courseId > node->course.courseId) {
        // Insert in right subtree (larger course ID)
        node->right = insert(node->right, course);
    }
    // If course IDs are equal, do not insert duplicate

    return node;
}

/**
 * Search for a course by ID (public interface)
 * Converts search key to uppercase for case-insensitive search
 */
Course BinarySearchTree::Search(string courseId) {
    // Convert to uppercase for case-insensitive search
    transform(courseId.begin(), courseId.end(), courseId.begin(), ::toupper);
    return search(root, courseId);
}

/**
 * Private recursive search method
 * Uses binary search tree properties for efficient lookup
 */
Course BinarySearchTree::search(Node* node, string courseId) {
    // Base case: node not found
    if (node == nullptr) {
        return Course(); // Return empty course
    }

    // Match found
    if (node->course.courseId == courseId) {
        return node->course;
    }

    // Search left subtree if target is smaller
    if (courseId < node->course.courseId) {
        return search(node->left, courseId);
    }

    // Search right subtree if target is larger
    return search(node->right, courseId);
}

/**
 * Print all courses in alphanumeric order (public interface)
 */
void BinarySearchTree::PrintCourseList() {
    cout << "\nHere is a sample schedule:\n" << endl;
    inOrder(root);
    cout << endl;
}

/**
 * Private in-order traversal method
 * Visits nodes in sorted order: left, root, right
 */
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        // Traverse left subtree
        inOrder(node->left);

        // Print current node (course ID and title)
        cout << node->course.courseId << ", " << node->course.courseTitle << endl;

        // Traverse right subtree
        inOrder(node->right);
    }
}

//============================================================================
// Helper Functions
//============================================================================

/**
 * Display the main menu options to the user
 */
void displayMenu() {
    cout << "\n  1. Load Data Structure." << endl;
    cout << "  2. Print Course List." << endl;
    cout << "  3. Print Course." << endl;
    cout << "  9. Exit" << endl;
    cout << "\n  What would you like to do? ";
}

/**
 * Parse a single line from CSV file and create a Course object
 *
 * @param line Single line from CSV file
 * @return Course object populated with data from the line
 */
Course parseLine(string line) {
    Course course;
    stringstream ss(line);
    string token;
    int fieldCount = 0;

    // Parse each comma-separated field
    while (getline(ss, token, ',')) {
        if (fieldCount == 0) {
            // First field: Course ID (convert to uppercase)
            course.courseId = token;
            transform(course.courseId.begin(), course.courseId.end(),
                     course.courseId.begin(), ::toupper);
        }
        else if (fieldCount == 1) {
            // Second field: Course Title
            course.courseTitle = token;
        }
        else {
            // Remaining fields: Prerequisites (skip empty fields)
            if (!token.empty()) {
                transform(token.begin(), token.end(), token.begin(), ::toupper);
                course.prerequisites.push_back(token);
            }
        }
        fieldCount++;
    }

    return course;
}

/**
 * Load course data from CSV file into the Binary Search Tree
 * Validates file existence and handles parsing errors
 *
 * @param filename Path to the CSV file
 * @param bst Reference to the Binary Search Tree to populate
 * @return true if file loaded successfully, false otherwise
 */
bool loadDataStructure(string filename, BinarySearchTree& bst) {
    ifstream file(filename);

    // Check if file opened successfully
    if (!file.is_open()) {
        cout << "Error: Could not open file '" << filename << "'" << endl;
        cout << "Please check that the file exists and try again." << endl;
        return false;
    }

    string line;
    int lineCount = 0;
    int coursesLoaded = 0;

    // Read file line by line
    while (getline(file, line)) {
        lineCount++;

        // Skip empty lines
        if (line.empty()) {
            continue;
        }

        // Parse the line and create a course
        Course course = parseLine(line);

        // Validate that course has at least ID and title
        if (!course.courseId.empty() && !course.courseTitle.empty()) {
            bst.Insert(course);
            coursesLoaded++;
        }
        else {
            cout << "Warning: Invalid data format on line " << lineCount << endl;
        }
    }

    file.close();

    // Display success message
    cout << "\nSuccess: " << coursesLoaded << " courses loaded from file." << endl;
    return true;
}

/**
 * Display detailed information for a specific course
 * Shows course ID, title, and all prerequisites
 *
 * @param bst Reference to the Binary Search Tree
 */
void printCourseInformation(BinarySearchTree& bst) {
    string courseId;

    cout << "\nWhat course do you want to know about? ";
    cin >> courseId;

    // Search for the course
    Course course = bst.Search(courseId);

    // Check if course was found
    if (course.courseId.empty()) {
        cout << "Error: Course " << courseId << " not found." << endl;
        return;
    }

    // Display course information
    cout << "\n" << course.courseId << ", " << course.courseTitle << endl;

    // Display prerequisites if any exist
    if (!course.prerequisites.empty()) {
        cout << "Prerequisites: ";
        for (size_t i = 0; i < course.prerequisites.size(); i++) {
            cout << course.prerequisites[i];
            // Add comma separator between prerequisites (except after last one)
            if (i < course.prerequisites.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
    else {
        cout << "Prerequisites: None" << endl;
    }
}

//============================================================================
// Main Function
//============================================================================

/**
 * Main program entry point
 * Provides menu-driven interface for course advising system
 */
int main() {
    BinarySearchTree bst;  // Create Binary Search Tree to store courses
    string filename;       // File path for CSV input
    int choice = 0;        // User's menu choice
    bool dataLoaded = false; // Flag to track if data has been loaded

    cout << "Welcome to the course planner.\n" << endl;

    // Main program loop - continues until user selects exit (option 9)
    while (choice != 9) {
        displayMenu();
        cin >> choice;

        // Check if input failed (non-numeric input)
        if (cin.fail()) {
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            cout << "\nInvalid input. Please enter a number." << endl;
            continue; // Skip to next iteration
        }

        // Clear input buffer to handle any extra characters
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                // Load Data Structure from file
                cout << "\nEnter the file name: ";
                getline(cin, filename);

                if (loadDataStructure(filename, bst)) {
                    dataLoaded = true;
                }
                break;

            case 2:
                // Print Course List (sorted alphanumerically)
                if (!dataLoaded) {
                    cout << "\nError: No data loaded. Please load data first (Option 1)." << endl;
                }
                else {
                    bst.PrintCourseList();
                }
                break;

            case 3:
                // Print Course Information (individual course lookup)
                if (!dataLoaded) {
                    cout << "\nError: No data loaded. Please load data first (Option 1)." << endl;
                }
                else {
                    printCourseInformation(bst);
                }
                break;

            case 9:
                // Exit the program
                cout << "\nThank you for using the course planner!" << endl;
                break;

            default:
                // Handle invalid menu choices
                cout << "\n" << choice << " is not a valid option." << endl;
                break;
        }
    }

    return 0;
}
