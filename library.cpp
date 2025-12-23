#include <iostream>
#include <string>
using namespace std;

struct Book {
    int id;
    string name;
    string author;
    int copies;
    Book* next;
};

Book* head = nullptr;
bool isIdExists(int id) {
    Book* temp = head;
    while (temp != nullptr) {
        if (temp->id == id) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

void addBook(int id, string name, string author, int copies) {

    if (isIdExists(id)) {
        cout << "Error: Book ID already exists.\n";
        return;
    }

    Book* newBook = new Book();
    newBook->id = id;
    newBook->name = name;
    newBook->author = author;
    newBook->copies = copies;
    newBook->next = nullptr;

    if (head == nullptr) {
        head = newBook;
    } else {
        Book* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newBook;
    }

    cout << "Book Added Successfully.\n";
}


void deleteBook(int id) {
    if (head == nullptr) {
        cout << "Library is Empty.\n";
        return;
    }

    if (head->id == id) {
        Book* temp = head;
        head = head->next;
        delete temp;
        cout << "Book Deleted Successfully.\n";
        return;
    }

    Book* temp = head;
    while (temp->next != nullptr && temp->next->id != id) {
        temp = temp->next;
    }

    if (temp->next == nullptr) {
        cout << "Book Not Found.\n";
    } else {
        Book* toDelete = temp->next;
        temp->next = temp->next->next;
        delete toDelete;
        cout << "Book Deleted Successfully.\n";
    }
}

void searchBook(int id) {
    Book* temp = head;
    while (temp != nullptr) {
        if (temp->id == id) {
            cout << "ID: " << temp->id << "\n";
            cout << "Name: " << temp->name << "\n";
            cout << "Author: " << temp->author << "\n";
            cout << "Copies: " << temp->copies << "\n";
            return;
        }
        temp = temp->next;
    }
    cout << "Book Not Found.\n";
}

void displayBooks() {
    if (head == nullptr) {
        cout << "No Books in Library.\n";
        return;
    }

    Book* temp = head;
    while (temp != nullptr) {
        cout << "ID: " << temp->id 
             << " | Name: " << temp->name
             << " | Author: " << temp->author
             << " | Copies: " << temp->copies << "\n";
        temp = temp->next;
    }
}


int main() {
    int choice, id, copies;
    string name, author;

    while (true) {
        cout << "\n1. Add Book\n2. Delete Book\n3. Search Book\n4. Display All Books\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Book Name: ";
                getline(cin, name);
                cout << "Enter Author Name: ";
                getline(cin, author);
                cout << "Enter Copies: ";
                cin >> copies;
                addBook(id, name, author, copies);
                break;

            case 2:
                cout << "Enter Book ID to Delete: ";
                cin >> id;
                deleteBook(id);
                break;

            case 3:
                cout << "Enter Book ID to Search: ";
                cin >> id;
                searchBook(id);
                break;

            case 4:
                displayBooks();
                break;

            case 5:
                return 0;

            default:
                cout<< "Invalid Choice.\n";
        }
    }
}
