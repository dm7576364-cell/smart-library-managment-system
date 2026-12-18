#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_BOOKS = 100;
const int MAX_MEMBERS = 100;
const int MAX_LOANS = 1000;
const string DATA_FILE = "library_data.txt";

struct Book {
    int id;
    string title;
    string author;
    string category;
    int quantity;
    int available;
};

struct Member {
    int id;
    string name;
    string phone;
};

struct Loan {
    int bookID;
    int memberID;
};

Book books[MAX_BOOKS];
Member members[MAX_MEMBERS];
Loan loans[MAX_LOANS];

int bookCount = 0;
int memberCount = 0;
int loanCount = 0;
int nextBookID = 1001;
int nextMemberID = 5001;

// Reads a whole line after clearing the rest of the previous input line.
void clearInputLine() {
    cin.ignore(1000, '\n');
}

int findBookIndex(int id) {
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findMemberIndex(int id) {
    for (int i = 0; i < memberCount; i++) {
        if (members[i].id == id) {
            return i;
        }
    }
    return -1;
}

int countBorrowedCopies(int bookID) {
    int count = 0;
    for (int i = 0; i < loanCount; i++) {
        if (loans[i].bookID == bookID) {
            count++;
        }
    }
    return count;
}

void addBook() {
    if (bookCount >= MAX_BOOKS) {
        cout << "Book storage is full.\n";
        return;
    }

    Book newBook;
    newBook.id = nextBookID++;

    cout << "Enter book title: ";
    clearInputLine();
    getline(cin, newBook.title);

    cout << "Enter author name: ";
    getline(cin, newBook.author);

    cout << "Enter category: ";
    getline(cin, newBook.category);

    cout << "Enter quantity: ";
    if (!(cin >> newBook.quantity) || newBook.quantity <= 0) {
        cin.clear();
        clearInputLine();
        cout << "Invalid quantity. Book was not added.\n";
        nextBookID--;
        return;
    }
    clearInputLine();

    newBook.available = newBook.quantity;
    books[bookCount] = newBook;
    bookCount++;

    cout << "Book added successfully. Book ID: " << newBook.id << "\n";
}

void displayBooks() {
    if (bookCount == 0) {
        cout << "No books found.\n";
        return;
    }

    cout << "\n--- BOOK LIST ---\n";
    for (int i = 0; i < bookCount; i++) {
        cout << "ID: " << books[i].id
             << "\nTitle: " << books[i].title
             << "\nAuthor: " << books[i].author
             << "\nCategory: " << books[i].category
             << "\nQuantity: " << books[i].quantity
             << "\nAvailable: " << books[i].available
             << "\n-------------------------\n";
    }
}

void searchBook() {
    int id;
    cout << "Enter book ID: ";
    if (!(cin >> id)) {
        cin.clear();
        clearInputLine();
        cout << "Invalid ID.\n";
        return;
    }
    clearInputLine();

    int index = findBookIndex(id);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    cout << "\nBook found:\n";
    cout << "ID: " << books[index].id
         << "\nTitle: " << books[index].title
         << "\nAuthor: " << books[index].author
         << "\nCategory: " << books[index].category
         << "\nQuantity: " << books[index].quantity
         << "\nAvailable: " << books[index].available << "\n";
}

void updateBook() {
    int id;
    cout << "Enter book ID to update: ";
    if (!(cin >> id)) {
        cin.clear();
        clearInputLine();
        cout << "Invalid ID.\n";
        return;
    }
    clearInputLine();

    int index = findBookIndex(id);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    int borrowed = countBorrowedCopies(id);
    string newTitle, newAuthor, newCategory;
    int newQuantity;

    cout << "Enter new title: ";
    getline(cin, newTitle);
    cout << "Enter new author: ";
    getline(cin, newAuthor);
    cout << "Enter new category: ";
    getline(cin, newCategory);
    cout << "Enter new total quantity: ";

    if (!(cin >> newQuantity) || newQuantity < borrowed) {
        cin.clear();
        clearInputLine();
        cout << "Invalid quantity. It cannot be less than the number of borrowed copies (" 
             << borrowed << ").\n";
        return;
    }
    clearInputLine();

    books[index].title = newTitle;
    books[index].author = newAuthor;
    books[index].category = newCategory;
    books[index].quantity = newQuantity;
    books[index].available = newQuantity - borrowed;

    cout << "Book updated successfully.\n";
}

void deleteBook() {
    int id;
    cout << "Enter book ID to delete: ";
    if (!(cin >> id)) {
        cin.clear();
        clearInputLine();
        cout << "Invalid ID.\n";
        return;
    }
    clearInputLine();

    int index = findBookIndex(id);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    if (countBorrowedCopies(id) > 0) {
        cout << "This book cannot be deleted because copies are currently borrowed.\n";
        return;
    }

    for (int i = index; i < bookCount - 1; i++) {
        books[i] = books[i + 1];
    }
    bookCount--;
    cout << "Book deleted successfully.\n";
}

void registerMember() {
    if (memberCount >= MAX_MEMBERS) {
        cout << "Member storage is full.\n";
        return;
    }

    Member newMember;
    newMember.id = nextMemberID++;

    cout << "Enter member name: ";
    clearInputLine();
    getline(cin, newMember.name);

    cout << "Enter phone number: ";
    getline(cin, newMember.phone);

    members[memberCount] = newMember;
    memberCount++;

    cout << "Member registered successfully. Member ID: "
         << newMember.id << "\n";
}

void displayMembers() {
    if (memberCount == 0) {
        cout << "No members registered.\n";
        return;
    }

    cout << "\n--- MEMBER LIST ---\n";
    for (int i = 0; i < memberCount; i++) {
        cout << "ID: " << members[i].id
             << "\nName: " << members[i].name
             << "\nPhone: " << members[i].phone
             << "\n-------------------------\n";
    }
}

void borrowBook() {
    if (loanCount >= MAX_LOANS) {
        cout << "Loan storage is full.\n";
        return;
    }

    int bookID, memberID;
    cout << "Enter book ID: ";
    if (!(cin >> bookID)) {
        cin.clear();
        clearInputLine();
        cout << "Invalid book ID.\n";
        return;
    }

    cout << "Enter member ID: ";
    if (!(cin >> memberID)) {
        cin.clear();
        clearInputLine();
        cout << "Invalid member ID.\n";
        return;
    }
    clearInputLine();

    int bookIndex = findBookIndex(bookID);
    int memberIndex = findMemberIndex(memberID);

    if (bookIndex == -1) {
        cout << "Book not found.\n";
        return;
    }
    if (memberIndex == -1) {
        cout << "Member not found.\n";
        return;
    }
    if (books[bookIndex].available <= 0) {
        cout << "No available copies of this book.\n";
        return;
    }

    loans[loanCount].bookID = bookID;
    loans[loanCount].memberID = memberID;
    loanCount++;
    books[bookIndex].available--;

    cout << "Book borrowed successfully.\n";
}

void returnBook() {
    int bookID, memberID;
    cout << "Enter book ID: ";
    if (!(cin >> bookID)) {
        cin.clear();
        clearInputLine();
        cout << "Invalid book ID.\n";
        return;
    }

    cout << "Enter member ID: ";
    if (!(cin >> memberID)) {
        cin.clear();
        clearInputLine();
        cout << "Invalid member ID.\n";
        return;
    }
    clearInputLine();

    int loanIndex = -1;
    for (int i = 0; i < loanCount; i++) {
        if (loans[i].bookID == bookID && loans[i].memberID == memberID) {
            loanIndex = i;
            break;
        }
    }

    if (loanIndex == -1) {
        cout << "No matching active loan was found.\n";
        return;
    }

    int bookIndex = findBookIndex(bookID);
    if (bookIndex != -1) {
        books[bookIndex].available++;
    }

    for (int i = loanIndex; i < loanCount - 1; i++) {
        loans[i] = loans[i + 1];
    }
    loanCount--;

    cout << "Book returned successfully.\n";
}

void saveData() {
    ofstream file(DATA_FILE.c_str());

    if (!file) {
        cout << "Error: Could not save data.\n";
        return;
    }

    file << bookCount << " " << memberCount << " " << loanCount << " "
         << nextBookID << " " << nextMemberID << "\n";

    for (int i = 0; i < bookCount; i++) {
        file << books[i].id << "\n"
             << books[i].title << "\n"
             << books[i].author << "\n"
             << books[i].category << "\n"
             << books[i].quantity << "\n"
             << books[i].available << "\n";
    }

    for (int i = 0; i < memberCount; i++) {
        file << members[i].id << "\n"
             << members[i].name << "\n"
             << members[i].phone << "\n";
    }

    for (int i = 0; i < loanCount; i++) {
        file << loans[i].bookID << " " << loans[i].memberID << "\n";
    }

    file.close();
    cout << "Data saved successfully.\n";
}

void loadData() {
    ifstream file(DATA_FILE.c_str());

    if (!file) {
        cout << "No saved data found. Starting with an empty library.\n";
        return;
    }

    file >> bookCount >> memberCount >> loanCount
         >> nextBookID >> nextMemberID;
    file.ignore(1000, '\n');

    if (bookCount < 0 || bookCount > MAX_BOOKS ||
        memberCount < 0 || memberCount > MAX_MEMBERS ||
        loanCount < 0 || loanCount > MAX_LOANS) {
        bookCount = 0;
        memberCount = 0;
        loanCount = 0;
        nextBookID = 1001;
        nextMemberID = 5001;
        cout << "Saved data is invalid. Starting with an empty library.\n";
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        file >> books[i].id;
        file.ignore(1000, '\n');
        getline(file, books[i].title);
        getline(file, books[i].author);
        getline(file, books[i].category);
        file >> books[i].quantity >> books[i].available;
        file.ignore(1000, '\n');
    }

    for (int i = 0; i < memberCount; i++) {
        file >> members[i].id;
        file.ignore(1000, '\n');
        getline(file, members[i].name);
        getline(file, members[i].phone);
    }

    for (int i = 0; i < loanCount; i++) {
        file >> loans[i].bookID >> loans[i].memberID;
    }

    file.close();
    cout << "Data loaded successfully.\n";
}

void showMenu() {
    cout << "\n========== SMART LIBRARY MANAGEMENT SYSTEM ==========\n";
    cout << "1. Add Book\n";
    cout << "2. Display Books\n";
    cout << "3. Search Book\n";
    cout << "4. Update Book\n";
    cout << "5. Delete Book\n";
    cout << "6. Register Member\n";
    cout << "7. Display Members\n";
    cout << "8. Borrow Book\n";
    cout << "9. Return Book\n";
    cout << "10. Save and Exit\n";
    cout << "======================================================\n";
    cout << "Enter your choice: ";
}

int main() {
    loadData();

    int choice;
    do {
        showMenu();

        if (!(cin >> choice)) {
            cin.clear();
            clearInputLine();
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: updateBook(); break;
            case 5: deleteBook(); break;
            case 6: registerMember(); break;
            case 7: displayMembers(); break;
            case 8: borrowBook(); break;
            case 9: returnBook(); break;
            case 10:
                saveData();
                cout << "Thank you for using Smart Library Management System.\n";
                break;
            default:
                cout << "Invalid choice. Please choose from 1 to 10.\n";
        }
    } while (choice != 10);

    return 0;
}
