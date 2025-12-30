#include<iostream>
#include<string>
using namespace std;

// ================= BOOK CLASS =================
class Book {
public:
    int id;
    string title, genre, author;
    bool isIssued;
    int dueDays;

    Book() : id(0), isIssued(false), dueDays(0) {}

    Book(int i, string t, string g, string a)
        : id(i), title(t), genre(g), author(a),
          isIssued(false), dueDays(0) {}

    void showStatus() {
        cout << "\nBook ID: " << id
             << "\nTitle: " << title
             << "\nGenre: " << genre
             << "\nAuthor: " << author
             << "\nStatus: " << (isIssued ? "Issued" : "Available");
        if (isIssued)
            cout << " | Due in " << dueDays << " days";
        cout << "\n-------------------------\n";
    }
};

// ================= USER CLASS =================
class User {
protected:
    string role;
    int borrowLimit, borrowDuration;
    float fine;

public:
    User(string r, int limit, int duration)
        : role(r), borrowLimit(limit),
          borrowDuration(duration), fine(0) {}

    virtual void borrowBook(Book &b) {
        if (!b.isIssued) {
            b.isIssued = true;
            b.dueDays = borrowDuration;
            cout << "Book borrowed successfully.\n";
        } else {
            cout << "Book already issued.\n";
        }
    }

    virtual void returnBook(Book &b, int lateDays) {
        if (b.isIssued) {
            b.isIssued = false;
            b.dueDays = 0;
            if (lateDays > 0) {
                fine += lateDays * 2;
                cout << "Late fine applied: ₹" << lateDays * 2 << "\n";
            } else {
                cout << "Returned on time.\n";
            }
        }
    }

    void payFine(float amount) {
        if (fine == 0) {
            cout << "No pending fine.\n";
            return;
        }
        if (amount >= fine) {
            fine = 0;
            cout << "Fine cleared.\n";
        } else {
            fine -= amount;
            cout << "Remaining fine: ₹" << fine << "\n";
        }
    }

    void searchBook(Book books[], int count, string title) {
        for (int i = 0; i < count; i++) {
            if (books[i].title == title) {
                books[i].showStatus();
                return;
            }
        }
        cout << "Book not found.\n";
    }
};

// ================= ACCOUNT CLASS =================
class Account : public User {
public:
    int borrowedBooks, returnedBooks;

    Account(string r, int limit, int duration)
        : User(r, limit, duration),
          borrowedBooks(0), returnedBooks(0) {}

    // Student Account Display
    void showStudentAccount() {
        cout << "\n===== STUDENT ACCOUNT =====\n";
        cout << "Role: " << role << "\n";
        cout << "Borrowed Books: " << borrowedBooks << "\n";
        cout << "Returned Books: " << returnedBooks << "\n";
        cout << "Pending Fine: ₹" << fine << "\n";
    }

    // Library Account Display
    void showLibraryAccount() {
        cout << "\n===== LIBRARY RECORD =====\n";
        cout << "Total Issued Books: " << borrowedBooks << "\n";
        cout << "Total Returned Books: " << returnedBooks << "\n";
    }
};

// ================= LIBRARIAN CLASS =================
class Librarian {
private:
    Book *library;
    int &bookCount;

public:
    Librarian(Book *lib, int &count)
        : library(lib), bookCount(count) {}

    void addBook() {
        int id;
        string title, genre, author;

        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Title: ";
        getline(cin, title);
        cout << "Enter Genre: ";
        getline(cin, genre);
        cout << "Enter Author: ";
        getline(cin, author);

        library[bookCount++] = Book(id, title, genre, author);
        cout << "Book added successfully.\n";
    }

    void issueBook(Book &b, Account &a) {
        a.borrowBook(b);
        a.borrowedBooks++;
    }

    void depositBook(Book &b, Account &a, int late) {
        a.returnBook(b, late);
        a.returnedBooks++;
    }
};

// ================= MAIN FUNCTION =================
int main() {
    Book library[100];
    int bookCount = 0;

    string role;
    int limit, duration;

    cout << "Enter Student Role: ";
    getline(cin, role);

    cout << "Borrow Limit: ";
    cin >> limit;

    cout << "Borrow Duration (days): ";
    cin >> duration;

    Account student(role, limit, duration);
    Account libraryAccount("Library", 100, 365);

    Librarian librarian(library, bookCount);

    int choice;
    do {
        cout << "\n====== LIBRARY MENU ======\n";
        cout << "1. Add Book\n";
        cout << "2. Show Books\n";
        cout << "3. Borrow Book\n";
        cout << "4. Return Book\n";
        cout << "5. Pay Fine\n";
        cout << "6. Search Book\n";
        cout << "7. Student Account\n";
        cout << "8. Library Account\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            librarian.addBook();
            break;

        case 2:
            for (int i = 0; i < bookCount; i++)
                library[i].showStatus();
            break;

        case 3: {
            int id;
            cout << "Enter Book ID: ";
            cin >> id;
            for (int i = 0; i < bookCount; i++)
                if (library[i].id == id) {
                    librarian.issueBook(library[i], student);
                    libraryAccount.borrowedBooks++;
                }
            break;
        }

        case 4: {
            int id, late;
            cout << "Enter Book ID: ";
            cin >> id;
            cout << "Days Late: ";
            cin >> late;
            for (int i = 0; i < bookCount; i++)
                if (library[i].id == id) {
                    librarian.depositBook(library[i], student, late);
                    libraryAccount.returnedBooks++;
                }
            break;
        }

        case 5: {
            float amt;
            cout << "Enter amount: ₹";
            cin >> amt;
            student.payFine(amt);
            break;
        }

        case 6: {
            string title;
            cin.ignore();
            cout << "Enter Title: ";
            getline(cin, title);
            student.searchBook(library, bookCount, title);
            break;
        }

        case 7:
            student.showStudentAccount();
            break;

        case 8:
            libraryAccount.showLibraryAccount();
            break;

        case 0:
            cout << "Thank you!\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
