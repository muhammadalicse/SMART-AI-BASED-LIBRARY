#include <iostream>
#include <string>
#include <fstream>
#include <cctype>
#include <limits>
using namespace std;

const int MAX = 10;
const int MAX_RECORDS = 50;
const string DATA_FILE = "library_data.txt";

struct Book {
    int id;
    string title;
    string author;
    int year;
    int pages;
    string summary;
    int totalCopies;
    int availableCopies;
    int timesIssued;
};

struct IssueRecord {
    string member;
    int bookId;
    bool active;
};

void setBook(Book &b, int id, string title, string author, int year,
             int pages, string summary, int copies) {
    b.id = id;
    b.title = title;
    b.author = author;
    b.year = year;
    b.pages = pages;
    b.summary = summary;
    b.totalCopies = copies;
    b.availableCopies = copies;
    b.timesIssued = 0;
}

void loadBooks(Book lib[]) {
    setBook(lib[0], 1, "The C++ Programming Language", "Bjarne Stroustrup", 2013, 1376,
            "Written by the creator of C++. Covers the language from basics to advanced topics like templates and STL.", 3);
    setBook(lib[1], 2, "Clean Code", "Robert C. Martin", 2008, 464,
            "Teaches how to write readable, maintainable code using good naming, small functions and clean design.", 2);
    setBook(lib[2], 3, "Introduction to Algorithms", "Thomas H. Cormen", 2009, 1312,
            "Complete guide to algorithms: sorting, searching, graphs and data structures with analysis.", 2);
    setBook(lib[3], 4, "The Pragmatic Programmer", "Andrew Hunt", 1999, 352,
            "Practical tips and habits to become a better, more efficient and adaptable programmer.", 2);
    setBook(lib[4], 5, "Harry Potter and the Philosopher's Stone", "J.K. Rowling", 1997, 223,
            "A young boy discovers he is a wizard and begins his first year at Hogwarts School of Magic.", 3);
    setBook(lib[5], 6, "1984", "George Orwell", 1949, 328,
            "A dystopian story of a totalitarian state where Big Brother controls thoughts and truth.", 2);
    setBook(lib[6], 7, "The Alchemist", "Paulo Coelho", 1988, 208,
            "A shepherd boy travels in search of treasure and learns to follow his dreams.", 3);
    setBook(lib[7], 8, "Atomic Habits", "James Clear", 2018, 320,
            "Shows how tiny daily habits compound into big life changes.", 2);
    setBook(lib[8], 9, "Sapiens", "Yuval Noah Harari", 2011, 443,
            "A brief history of humankind from the Stone Age to the modern era.", 1);
    setBook(lib[9], 10, "Rich Dad Poor Dad", "Robert Kiyosaki", 1997, 336,
            "Personal finance lessons comparing two mindsets about money, assets and investing.", 2);
}

string toLower(string s) {
    for (int i = 0; i < (int)s.length(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

bool contains(const string &text, const string &word) {
    return toLower(text).find(toLower(word)) != string::npos;
}

int readInt() {
    string line;
    getline(cin, line);
    try {
        size_t pos;
        int value = stoi(line, &pos);
        if (pos != line.length()) return -1;
        return value;
    } catch (...) {
        return -1;
    }
}

string readText(const string &prompt) {
    string s;
    do {
        cout << prompt;
        getline(cin, s);
        if (s.empty())
            cout << "Input khali nahi ho sakta, dobara likhein.\n";
    } while (s.empty());
    return s;
}

int findIndexById(const Book lib[], int id) {
    for (int i = 0; i < MAX; i++)
        if (lib[i].id == id) return i;
    return -1;
}

int readBookId() {
    int id;
    do {
        cout << "Book ID likhein (1-" << MAX << "): ";
        id = readInt();
        if (id < 1 || id > MAX)
            cout << "Galat ID! 1 se " << MAX << " ke beech likhein.\n";
    } while (id < 1 || id > MAX);
    return id;
}

void displayBook(const Book &b) {
    cout << "\n----------------------------------------\n";
    cout << "ID        : " << b.id << endl;
    cout << "Title     : " << b.title << endl;
    cout << "Author    : " << b.author << endl;
    cout << "Year      : " << b.year << endl;
    cout << "Pages     : " << b.pages << endl;
    cout << "Available : " << b.availableCopies << " / " << b.totalCopies << " copies\n";
    cout << "Summary   : " << b.summary << endl;
    cout << "----------------------------------------\n";
}

void displayAll(const Book lib[]) {
    cout << "\n========== ALL BOOKS ==========\n";
    for (int i = 0; i < MAX; i++)
        cout << "ID " << lib[i].id << ". " << lib[i].title << " (" << lib[i].author
             << ", " << lib[i].year << ", " << lib[i].pages << " pages) ["
             << lib[i].availableCopies << "/" << lib[i].totalCopies << " available]\n";
}

void searchByTitle(const Book lib[], const string &key) {
    bool found = false;
    for (int i = 0; i < MAX; i++) {
        if (contains(lib[i].title, key)) {
            displayBook(lib[i]);
            found = true;
        }
    }
    if (!found) cout << "\nSorry, is naam ki koi book nahi mili.\n";
}

void searchByAuthor(const Book lib[], const string &key) {
    bool found = false;
    for (int i = 0; i < MAX; i++) {
        if (contains(lib[i].author, key)) {
            displayBook(lib[i]);
            found = true;
        }
    }
    if (!found) cout << "\nSorry, is author ki koi book nahi mili.\n";
}

void sortBooks(Book lib[], int choice) {
    for (int i = 0; i < MAX - 1; i++) {
        for (int j = 0; j < MAX - i - 1; j++) {
            bool swapNeeded = false;
            if (choice == 1)
                swapNeeded = toLower(lib[j].title) > toLower(lib[j + 1].title);
            else if (choice == 2)
                swapNeeded = lib[j].year > lib[j + 1].year;
            else if (choice == 3)
                swapNeeded = lib[j].pages > lib[j + 1].pages;

            if (swapNeeded) {
                Book temp = lib[j];
                lib[j] = lib[j + 1];
                lib[j + 1] = temp;
            }
        }
    }
    cout << "\nBooks sort ho gayin!\n";
}

void issueBook(Book lib[], IssueRecord rec[], int &recCount) {
    if (recCount >= MAX_RECORDS) {
        cout << "\nRecord memory full hai, aur issue nahi ho sakti.\n";
        return;
    }

    displayAll(lib);
    int id = readBookId();
    int idx = findIndexById(lib, id);

    if (lib[idx].availableCopies == 0) {
        cout << "\nSorry, \"" << lib[idx].title << "\" ki koi copy available nahi hai.\n";
        return;
    }

    string member = readText("Member ka naam: ");

    for (int i = 0; i < recCount; i++) {
        if (rec[i].active && rec[i].bookId == id &&
            toLower(rec[i].member) == toLower(member)) {
            cout << "\n" << member << " ke paas yeh book pehle se issue hai.\n";
            return;
        }
    }

    rec[recCount].member = member;
    rec[recCount].bookId = id;
    rec[recCount].active = true;
    recCount++;

    lib[idx].availableCopies--;
    lib[idx].timesIssued++;
    cout << "\nBook \"" << lib[idx].title << "\" " << member << " ko issue ho gayi.\n";
}

void returnBook(Book lib[], IssueRecord rec[], int recCount) {
    int id = readBookId();
    string member = readText("Member ka naam: ");

    for (int i = 0; i < recCount; i++) {
        if (rec[i].active && rec[i].bookId == id &&
            toLower(rec[i].member) == toLower(member)) {
            rec[i].active = false;
            int idx = findIndexById(lib, id);
            lib[idx].availableCopies++;
            cout << "\nBook \"" << lib[idx].title << "\" wapis jama ho gayi. Shukriya!\n";
            return;
        }
    }
    cout << "\nIs member ke naam par yeh book issue nahi hai.\n";
}

void showIssued(const Book lib[], const IssueRecord rec[], int recCount) {
    bool any = false;
    cout << "\n===== ABHI ISSUE SHUDA BOOKS =====\n";
    for (int i = 0; i < recCount; i++) {
        if (rec[i].active) {
            int idx = findIndexById(lib, rec[i].bookId);
            if (idx != -1) {
                cout << "- " << lib[idx].title << "  -->  " << rec[i].member << endl;
                any = true;
            }
        }
    }
    if (!any) cout << "Abhi koi book issue nahi hai.\n";
}

void showSummary(const Book lib[], const IssueRecord rec[], int recCount) {
    int totalCopies = 0, available = 0, issuedNow = 0, bestIdx = 0;

    for (int i = 0; i < MAX; i++) {
        totalCopies += lib[i].totalCopies;
        available += lib[i].availableCopies;
        if (lib[i].timesIssued > lib[bestIdx].timesIssued) bestIdx = i;
    }
    for (int i = 0; i < recCount; i++)
        if (rec[i].active) issuedNow++;

    cout << "\n========== LIBRARY SUMMARY ==========\n";
    cout << "Total titles           : " << MAX << endl;
    cout << "Total copies           : " << totalCopies << endl;
    cout << "Available copies       : " << available << endl;
    cout << "Abhi issue (active)    : " << issuedNow << endl;
    cout << "Total issues (history) : " << recCount << endl;
    if (lib[bestIdx].timesIssued > 0)
        cout << "Sab se zyada issue     : " << lib[bestIdx].title
             << " (" << lib[bestIdx].timesIssued << " bar)\n";
    else
        cout << "Sab se zyada issue     : abhi koi issue nahi hui\n";
}

void saveData(const Book lib[], const IssueRecord rec[], int recCount) {
    ofstream out(DATA_FILE);
    if (!out) {
        cout << "\nFile save nahi ho saki.\n";
        return;
    }

    for (int i = 0; i < MAX; i++)
        out << lib[i].id << " " << lib[i].availableCopies << " " << lib[i].timesIssued << "\n";

    out << recCount << "\n";
    for (int i = 0; i < recCount; i++) {
        out << rec[i].bookId << " " << rec[i].active << "\n";
        out << rec[i].member << "\n";
    }
    out.close();
    cout << "\nData save ho gaya (" << DATA_FILE << ").\n";
}

void loadData(Book lib[], IssueRecord rec[], int &recCount) {
    ifstream in(DATA_FILE);
    if (!in) return;

    for (int i = 0; i < MAX; i++) {
        int id, avail, times;
        if (!(in >> id >> avail >> times)) {
            in.close();
            return;
        }
        int idx = findIndexById(lib, id);
        if (idx != -1 && avail >= 0 && avail <= lib[idx].totalCopies) {
            lib[idx].availableCopies = avail;
            lib[idx].timesIssued = times;
        }
    }

    int count;
    in >> count;
    if (!in || count < 0 || count > MAX_RECORDS) count = 0;

    recCount = 0;
    for (int i = 0; i < count; i++) {
        int bookId, active;
        in >> bookId >> active;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        string member;
        getline(in, member);
        if (!in) break;
        rec[recCount].bookId = bookId;
        rec[recCount].active = (active == 1);
        rec[recCount].member = member;
        recCount++;
    }
    in.close();
    cout << "Pichla saved data load ho gaya.\n";
}

void showMenu() {
    cout << "\n========== SMART LIBRARY ==========\n";
    cout << "1. Search book by title\n";
    cout << "2. Search book by author\n";
    cout << "3. Show all books\n";
    cout << "4. Sort books\n";
    cout << "5. Issue a book\n";
    cout << "6. Return a book\n";
    cout << "7. Show issued books\n";
    cout << "8. Library summary\n";
    cout << "9. Save data\n";
    cout << "0. Save and Exit\n";
    cout << "Enter choice: ";
}

int main() {
    Book library[MAX];
    IssueRecord records[MAX_RECORDS];
    int recordCount = 0;

    loadBooks(library);
    loadData(library, records, recordCount);

    int choice;
    do {
        showMenu();
        choice = readInt();

        switch (choice) {
        case 1: {
            string key = readText("Book ka naam likhein: ");
            searchByTitle(library, key);
            break;
        }
        case 2: {
            string key = readText("Author ka naam likhein: ");
            searchByAuthor(library, key);
            break;
        }
        case 3:
            displayAll(library);
            break;
        case 4: {
            cout << "1. Title (A-Z)\n2. Year\n3. Pages\nSort by: ";
            int s = readInt();
            if (s >= 1 && s <= 3) {
                sortBooks(library, s);
                displayAll(library);
            } else {
                cout << "Invalid option.\n";
            }
            break;
        }
        case 5:
            issueBook(library, records, recordCount);
            break;
        case 6:
            returnBook(library, records, recordCount);
            break;
        case 7:
            showIssued(library, records, recordCount);
            break;
        case 8:
            showSummary(library, records, recordCount);
            break;
        case 9:
            saveData(library, records, recordCount);
            break;
        case 0:
            saveData(library, records, recordCount);
            cout << "\nShukriya! Allah Hafiz.\n";
            break;
        default:
            cout << "\nGalat choice, dobara try karein.\n";
        }
    } while (choice != 0);

    return 0;
}
