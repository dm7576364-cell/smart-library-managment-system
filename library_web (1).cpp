// Smart Library Management System - WebAssembly version.
// Same logic as main.cpp, but cin/cout and file I/O are replaced by
// functions that JavaScript can call. Data is saved by JavaScript
// (localStorage) using exportData() / importData().
#include <emscripten.h>
#include <string>
#include <sstream>
using namespace std;

const int MAX_BOOKS = 100;
const int MAX_MEMBERS = 100;
const int MAX_LOANS = 1000;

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

static string out;  // keeps returned text alive after a function returns

static const char* reply(const string& s) {
    out = s;
    return out.c_str();
}

static string clean(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++) {
        if (r[i] == '\n' || r[i] == '\r') r[i] = ' ';
    }
    return r;
}

static string esc(const string& s) {
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '"' || c == '\\') { r += '\\'; r += c; }
        else if (c == '\n' || c == '\r') r += ' ';
        else r += c;
    }
    return r;
}

static string bookJson(const Book& b) {
    ostringstream o;
    o << "{\"id\":" << b.id
      << ",\"title\":\"" << esc(b.title)
      << "\",\"author\":\"" << esc(b.author)
      << "\",\"category\":\"" << esc(b.category)
      << "\",\"quantity\":" << b.quantity
      << ",\"available\":" << b.available << "}";
    return o.str();
}

static int findBookIndex(int id) {
    for (int i = 0; i < bookCount; i++)
        if (books[i].id == id) return i;
    return -1;
}

static int findMemberIndex(int id) {
    for (int i = 0; i < memberCount; i++)
        if (members[i].id == id) return i;
    return -1;
}

static int countBorrowedCopies(int bookID) {
    int count = 0;
    for (int i = 0; i < loanCount; i++)
        if (loans[i].bookID == bookID) count++;
    return count;
}

// Every action returns "OK: ..." or "ERROR: ..." so JavaScript can show it.
extern "C" {

EMSCRIPTEN_KEEPALIVE
const char* addBook(const char* title, const char* author,
                    const char* category, int quantity) {
    if (bookCount >= MAX_BOOKS) return reply("ERROR: Book storage is full.");
    if (string(title).empty()) return reply("ERROR: Title is required.");
    if (quantity <= 0) return reply("ERROR: Invalid quantity. Book was not added.");

    Book b;
    b.id = nextBookID++;
    b.title = clean(title);
    b.author = clean(author);
    b.category = clean(category);
    b.quantity = quantity;
    b.available = quantity;
    books[bookCount++] = b;

    return reply("OK: Book added successfully. Book ID: " + to_string(b.id));
}

EMSCRIPTEN_KEEPALIVE
const char* getBooks() {
    string s = "[";
    for (int i = 0; i < bookCount; i++) {
        if (i > 0) s += ",";
        s += bookJson(books[i]);
    }
    s += "]";
    return reply(s);
}

// Returns the book as JSON, or the text "null" when not found.
EMSCRIPTEN_KEEPALIVE
const char* searchBook(int id) {
    int index = findBookIndex(id);
    if (index == -1) return reply("null");
    return reply(bookJson(books[index]));
}

EMSCRIPTEN_KEEPALIVE
const char* updateBook(int id, const char* title, const char* author,
                       const char* category, int quantity) {
    int index = findBookIndex(id);
    if (index == -1) return reply("ERROR: Book not found.");

    int borrowed = countBorrowedCopies(id);
    if (quantity < borrowed || quantity <= 0) {
        return reply("ERROR: Invalid quantity. It cannot be less than the number of borrowed copies ("
                     + to_string(borrowed) + ").");
    }

    books[index].title = clean(title);
    books[index].author = clean(author);
    books[index].category = clean(category);
    books[index].quantity = quantity;
    books[index].available = quantity - borrowed;
    return reply("OK: Book updated successfully.");
}

EMSCRIPTEN_KEEPALIVE
const char* deleteBook(int id) {
    int index = findBookIndex(id);
    if (index == -1) return reply("ERROR: Book not found.");
    if (countBorrowedCopies(id) > 0)
        return reply("ERROR: This book cannot be deleted because copies are currently borrowed.");

    for (int i = index; i < bookCount - 1; i++) books[i] = books[i + 1];
    bookCount--;
    return reply("OK: Book deleted successfully.");
}

EMSCRIPTEN_KEEPALIVE
const char* registerMember(const char* name, const char* phone) {
    if (memberCount >= MAX_MEMBERS) return reply("ERROR: Member storage is full.");
    if (string(name).empty()) return reply("ERROR: Name is required.");

    Member m;
    m.id = nextMemberID++;
    m.name = clean(name);
    m.phone = clean(phone);
    members[memberCount++] = m;
    return reply("OK: Member registered successfully. Member ID: " + to_string(m.id));
}

EMSCRIPTEN_KEEPALIVE
const char* getMembers() {
    string s = "[";
    for (int i = 0; i < memberCount; i++) {
        if (i > 0) s += ",";
        s += "{\"id\":" + to_string(members[i].id)
           + ",\"name\":\"" + esc(members[i].name)
           + "\",\"phone\":\"" + esc(members[i].phone) + "\"}";
    }
    s += "]";
    return reply(s);
}

EMSCRIPTEN_KEEPALIVE
const char* getLoans() {
    string s = "[";
    for (int i = 0; i < loanCount; i++) {
        if (i > 0) s += ",";
        s += "{\"bookID\":" + to_string(loans[i].bookID)
           + ",\"memberID\":" + to_string(loans[i].memberID) + "}";
    }
    s += "]";
    return reply(s);
}

EMSCRIPTEN_KEEPALIVE
const char* borrowBook(int bookID, int memberID) {
    if (loanCount >= MAX_LOANS) return reply("ERROR: Loan storage is full.");

    int bookIndex = findBookIndex(bookID);
    int memberIndex = findMemberIndex(memberID);
    if (bookIndex == -1) return reply("ERROR: Book not found.");
    if (memberIndex == -1) return reply("ERROR: Member not found.");
    if (books[bookIndex].available <= 0)
        return reply("ERROR: No available copies of this book.");

    loans[loanCount].bookID = bookID;
    loans[loanCount].memberID = memberID;
    loanCount++;
    books[bookIndex].available--;
    return reply("OK: Book borrowed successfully.");
}

EMSCRIPTEN_KEEPALIVE
const char* returnBook(int bookID, int memberID) {
    int loanIndex = -1;
    for (int i = 0; i < loanCount; i++) {
        if (loans[i].bookID == bookID && loans[i].memberID == memberID) {
            loanIndex = i;
            break;
        }
    }
    if (loanIndex == -1) return reply("ERROR: No matching active loan was found.");

    int bookIndex = findBookIndex(bookID);
    if (bookIndex != -1) books[bookIndex].available++;

    for (int i = loanIndex; i < loanCount - 1; i++) loans[i] = loans[i + 1];
    loanCount--;
    return reply("OK: Book returned successfully.");
}

// Same text format as the console version's saveData().
EMSCRIPTEN_KEEPALIVE
const char* exportData() {
    ostringstream f;
    f << bookCount << " " << memberCount << " " << loanCount << " "
      << nextBookID << " " << nextMemberID << "\n";

    for (int i = 0; i < bookCount; i++) {
        f << books[i].id << "\n" << books[i].title << "\n"
          << books[i].author << "\n" << books[i].category << "\n"
          << books[i].quantity << "\n" << books[i].available << "\n";
    }
    for (int i = 0; i < memberCount; i++) {
        f << members[i].id << "\n" << members[i].name << "\n"
          << members[i].phone << "\n";
    }
    for (int i = 0; i < loanCount; i++) {
        f << loans[i].bookID << " " << loans[i].memberID << "\n";
    }
    return reply(f.str());
}

// Same logic as the console version's loadData().
EMSCRIPTEN_KEEPALIVE
const char* importData(const char* data) {
    istringstream file(data);
    int bc, mc, lc, nb, nm;

    if (!(file >> bc >> mc >> lc >> nb >> nm))
        return reply("ERROR: No saved data found.");
    file.ignore(1000, '\n');

    if (bc < 0 || bc > MAX_BOOKS || mc < 0 || mc > MAX_MEMBERS ||
        lc < 0 || lc > MAX_LOANS) {
        return reply("ERROR: Saved data is invalid. Starting with an empty library.");
    }

    bookCount = bc; memberCount = mc; loanCount = lc;
    nextBookID = nb; nextMemberID = nm;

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
    return reply("OK: Data loaded successfully.");
}

}  // extern "C"
