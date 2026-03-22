#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>

using namespace std;

class Copy
{
private:
    int id;
    int book_id;
    string rack;
    string status; // "Available" or "Issued"

public:
    Copy() : id(0), book_id(0), rack("Not Assigned"), status("Available")
    {
    }

    Copy(int c_id, int b_id, string r_location, string s_status) : id(c_id), book_id(b_id), rack(r_location), status(s_status)
    {
        // Body is empty
    }
    void setId(int id)
    {
        this->id = id;
    }

    int getId() const
    {
        return id;
    }

    string getStatus() const
    {
        return status;
    }

    void setStatus(string new_status)
    {
        status = new_status;
    }

    void display()
    {
        cout << "Copy [ID: " << id << " | Book ID: " << book_id << " | Rack: " << rack << " | Status: " << status << "]" << endl;
    }
};

class Book
{
private:
    int id;
    string title;
    string author;
    string subject;
    string isbn;
    double price;
    vector<Copy *> copy_list;

public:
    // Constructor
    Book() : id(0), title(""), author(""), subject(""), isbn(""), price(0.0)
    {
    }
    Book(int id, string title, string author, string subject, string isbn, float price) : id(id), title(title), author(author), subject(subject), isbn(isbn), price(price)
    {
    }

    void accepBookRecord()
    {
        cout << "\n--- Enter Book Details ---\n";
        cout << "Enter Book ID: ";
        cin >> id;

        cout << "Enter Title: ";
        cin >> title;

        cout << "Enter Author: ";
        cin >> author;

        cout << "Enter Subject: ";
        cin >> subject;

        cout << "Enter ISBN: ";
        cin >> isbn;

        cout << "Enter Price: ";
        cin >> price;
        cout << "---------------------------\n";
    }

    // Function to show details on the screen
    void displayBook()
    {
        cout << "\n[Book ID: " << id << "]\n";
        cout << "Title   : " << title << "\n";
        cout << "Author  : " << author << "\n";
        cout << "Subject : " << subject << "\n";
        cout << "ISBN    : " << isbn << "\n";
        cout << "Price   : " << "Rs. " << price << "\n";
        cout << "---------------------------\n";
    }

    // Getters for File I/O operations later
    int getId()
    {
        return id;
    }
    string getTitle()
    {
        return title;
    }

    void addCopy(Copy *c)
    {
        copy_list.push_back(c);
    }

    vector<Copy *> &getCopies()
    {
        return copy_list;
    }
};

class Date
{
public:
    int day, month, year;
    Date() : day(1), month(1), year(2024) {}

    void acceptDate()
    {
        cout << "   Day (DD): ";
        cin >> day;
        cout << "   Month (MM): ";
        cin >> month;
        cout << "   Year (YYYY): ";
        cin >> year;
    }

    void displayDate() const
    {
        cout << day << "/" << month << "/" << year;
    }
};

class Member
{
public:
    int id;
    string name;
    string email;
    string phone;
    Date nextpayment_duedate;
    bool is_paid;

    Member() : id(0), name(""), email(""), phone("")
    {
    }
    Member(int id, string name, string email, string phone, Date nextpayment_duedate) : id(id), name(name), email(email), phone(phone), nextpayment_duedate(nextpayment_duedate)
    {
    }

    void acceptMember()
    {
        cout << "\n--- Enter Member Details ---\n";
        cout << "ID: ";
        cin >> id;
        cout << "Name: ";
        cin >> name;
        cout << "Email: ";
        cin >> email;
        cout << "Phone: ";
        cin >> phone;
        char paid_choice;
        cout << "Has the member paid? (y/n): ";
        cin >> paid_choice;
        is_paid = (paid_choice == 'y' || paid_choice == 'Y');
    }

    // Function to output member data (Display)
    void displayMember()
    {
        cout << "\n===============================" << endl;
        cout << "ID: " << id << " Name: " << name << endl;
        cout << "Phone: " << phone << " Email: " << email << endl;
        cout << "Paid Status: " << (is_paid ? "ACTIVE" : "PENDING") << endl;

        // Calling Date class function to show the date
        cout << "Next Payment Due: ";
        nextpayment_duedate.displayDate();
        cout << endl;
        cout << "===============================" << endl;
    }
};
class Issue
{
public:
    int copy_id;
    int member_id;
    Date due_date;
    bool is_returned;

    Issue(int copy_id, int m_id, Date d) : copy_id(copy_id), member_id(m_id), due_date(d), is_returned(false) {}
};
class Payment
{
private:
    int id;        
    int member_id; 
    float amount;
    char type[50];            
    Date transaction_time;    
    Date nextpayment_duedate; 

public:
    Payment(void)
    {
    }
    // Constructor
    Payment(int p_id, int member_id, float amount, char type, Date p_trans, Date p_due) : transaction_time(p_trans), nextpayment_duedate(p_due)
    {
        this->id = p_id;
        this->member_id = member_id;
        this->amount = amount;
    }

    void display()
    {
        cout << "Payment ID: " << id << endl;
        cout << "Member ID: " << member_id << endl;
        cout << "Amount: " << amount << endl;
        cout << "Type: " << type << endl;

        cout << "Next Due Date: ";
        nextpayment_duedate.displayDate();
        cout << "----------------------" << endl;
    }
};

string regUser, regPass;
bool isLoggedIn = false;
int showMainMenu()
{
    int Mchoice;
    do
    {
        cout << "\n========== LIBRARIAN MAIN MENU ==========" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Manage Copies" << endl;
        cout << "3. Add Members" << endl;
        cout << "4. Issue Book" << endl;
        cout << "5. Return Book" << endl;
        cout << "6. Payment" << endl;
        cout << "7. Reports" << endl;
        cout << "0. Logout" << endl;
        cout << "Enter Choice: ";
        cin >> Mchoice;
        return Mchoice;
    } while (isLoggedIn && Mchoice != 0);
}


bool Menulist()
{
    int choice;
    string user, pass;

    while (true)
    {
        cout << "\n--- Welcome to Library System ---" << endl;
        cout << "1. Register Librarian" << endl;
        cout << "2. Login" << endl;
        cout << "0. Exit System" << endl;
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "Set Username: ";
            cin >> regUser;
            cout << "Set Password: ";
            cin >> regPass;
            cout << "Registration Successful!\n";
        }
        else if (choice == 2)
        {
            cout << "Enter Username: ";
            cin >> user;
            cout << "Enter Password: ";
            cin >> pass;

            if (user == regUser && pass == regPass && !regUser.empty())
            {
                isLoggedIn = true;
                cout << "Login Successful!\n";
                return true;
            }
            else
            {
                cout << "Invalid Credentials! Access Denied.\n";
            }
        }
        else if (choice == 0)
        {
            return false;
        }
    }
}

void issueBook(vector<Book *> &book_list, vector<Member *> &member_list, vector<Issue *> &issue_records)
{
    int m_id, b_id;
    cout << "\n--- Book Issue Process ---" << endl;
    cout << "Enter Member ID: ";
    cin >> m_id;
    cout << "Enter Book ID: ";
    cin >> b_id;

    // 1. Find Member and Check Payment
    Member *targetMember = nullptr;
    for (auto m : member_list)
    {
        if (m->id == m_id)
        {
            targetMember = m;
            break;
        }
    }

    if (!targetMember)
    {
        cout << "Error: Member not found!" << endl;
        return;
    }

    if (!targetMember->is_paid)
    {
        cout << "Reject Request: Member has pending payments." << endl;
        return;
    }

    // 2. Find Book
    Book *targetBook = nullptr;
    for (auto b : book_list)
    {
        if (b->getId() == b_id)
        {
            targetBook = b;
            break;
        }
    }

    if (!targetBook)
    {
        cout << "Error: Book not found!" << endl;
        return;
    }

    
    Copy *availableCopy = nullptr;
   
    for (auto c : targetBook->getCopies())
    {
        if (c->getStatus() == "Available")
        {
            availableCopy = c;
            break;
        }
    }

    
    if (availableCopy == nullptr)
    {
        cout << "Not available: No physical copies currently available in library." << endl;
    }
    else
    {
        
        availableCopy->setStatus("Issued");

        Date dueDate;
        cout << "Enter Due Date for return:" << endl;
        dueDate.acceptDate();


        Issue *newIssue = new Issue(availableCopy->getId(), targetMember->id, dueDate);
        issue_records.push_back(newIssue);

        cout << " Issue Successful!" << endl;
        cout << "Copy ID " << availableCopy->getId() << " assigned to " << targetMember->name << endl;
    }
}

void returnBook(vector<Issue *> &issue_records, vector<Copy *> &all_copies)
{
    int cid;
    cout << "\n--- Return Book Flow ---" << endl;

    cout << "Enter Copy ID to Return: ";
    cin >> cid;

    
    Issue *record = nullptr;
    for (auto i : issue_records) // i is an Issue*
    {
        if (i->copy_id == cid && !i->is_returned)
        {
            record = i;
            break;
        }
    }

    if (record == nullptr)
    {
        cout << " Error: No active issue record found for Copy ID " << cid << endl;
        return;
    }

    
    Date returnDate;
    cout << "Enter Today's Date (Return Date):" << endl;
    returnDate.acceptDate();

    long dueTotal = (record->due_date.year * 365) + (record->due_date.month * 30) + record->due_date.day;
    long returnTotal = (returnDate.year * 365) + (returnDate.month * 30) + returnDate.day;

    int delay = returnTotal - dueTotal;
    if (delay < 0)
        delay = 0; 

    
    int fine = delay * 5;

    record->is_returned = true;
    bool foundInMaster = false;
    for (auto c : all_copies)
    {
        if (c->getId() == cid)
        {
            c->setStatus("Available");
            foundInMaster = true;
            break;
        }
    }

    // 6. Summary Output
    cout << "\n--- Return Summary ---" << endl;
    if (delay > 0)
    {
        cout << " Overdue: " << delay << " days" << endl;
        cout << " Fine Charged: Rs. " << fine << endl;
    }
    else
    {
        cout << "Returned on time. No fine." << endl;
    }

    if (foundInMaster)
        cout << "Status: Copy " << cid << " is now AVAILABLE." << endl;
    else
        cout << " Warning: Record updated, but Copy not found in master list." << endl;
}

void manageCopies(vector<Book *> &book_list, vector<Copy *> &all_copies_master)
{
    int bid;
    cout << "\n--- Manage Book Copies ---" << endl;
    cout << "Enter Book ID to manage: ";
    cin >> bid;

    // 1. Find the Book
    Book *targetBook = nullptr;
    for (auto b : book_list)
    {
        if (b->getId() == bid)
        {
            targetBook = b;
            break;
        }
    }

    if (!targetBook)
    {
        cout << "Error: Book ID not found!" << endl;
        return;
    }

    // 2. Sub-menu for Manage Copies
    int subChoice;
    cout << "1. Add New Copy\n2. View All Copies of this Book\n0. Back\nEnter Choice: ";
    cin >> subChoice;

    if (subChoice == 1)
    {
        int cid;
        string rack;
        cout << "Enter New Copy ID: ";
        cin >> cid;
        cout << "Enter Rack Location: ";
        cin >> rack;

        // Create the copy
        Copy *newCopy = new Copy(cid, bid, rack, "Available");

        // Add to the Book's local list AND the system's master copy list
        targetBook->addCopy(newCopy);
        all_copies_master.push_back(newCopy);

        cout << " Copy added successfully to " << targetBook->getTitle() << endl;
    }
    else if (subChoice == 2)
    {
        cout << "\n--- Copies for: " << targetBook->getTitle() << " ---" << endl;
        if (targetBook->getCopies().empty())
        {
            cout << "No copies registered for this book." << endl;
        }
        else
        {
            for (auto c : targetBook->getCopies())
            {
                c->display();
            }
        }
    }
}

void processPayment(vector<Member *> &member_list, vector<Payment *> &payment_list)
{
    int mid;
    float amt;
    cout << "\n--- Process Payment ---" << endl;
    cout << "Enter Member ID: ";
    cin >> mid;

    // Find the Member
    Member *targetMember = nullptr;
    for (auto m : member_list)
    {
        if (m->id == mid)
        {
            targetMember = m;
            break;
        }
    }

    if (!targetMember)
    {
        cout << "Error: Member not found!" << endl;
        return;
    }

    // Process payment
    cout << "Enter Amount to Pay: ";
    cin >> amt;

    // Create Payment Record
    Date today, nextDue;
    cout << "Enter Transaction Date:" << endl;
    today.acceptDate();
    cout << "Enter Next Payment Due Date (Extension):" << endl;
    nextDue.acceptDate();

    // p_id is generated based on list size
    Payment *p = new Payment(payment_list.size() + 1, mid, amt, 'C', today, nextDue);
    payment_list.push_back(p);

    // Update Member Status
    targetMember->is_paid = true;
    targetMember->nextpayment_duedate = nextDue;

    cout << " Payment Successful! Member " << targetMember->name << " is now ACTIVE." << endl;
}

void generateReports(const vector<Book *> &book_list, const vector<Member *> &member_list, const vector<Issue *> &issue_records)
{
    int rChoice;
    cout << "\n========== REPORTS MENU ==========" << endl;
    cout << "1. View All Books\n2. View All Members\n3. View Active Issues\n0. Back\nEnter Choice: ";
    cin >> rChoice;

    switch (rChoice)
    {
    case 1:
        cout << "\n--- Book Inventory ---" << endl;
        for (auto b : book_list)
            b->displayBook();
        break;
    case 2:
        cout << "\n--- Member List ---" << endl;
        for (auto m : member_list)
            m->displayMember();
        break;
    case 3:
        cout << "\n--- Active Issue Records ---" << endl;
        for (auto i : issue_records)
        {
            if (!i->is_returned)
            {
                cout << "Copy ID: " << i->copy_id << " | Member ID: " << i->member_id << " | Due: ";
                i->due_date.displayDate();
                cout << endl;
            }
        }
        break;
    default:
        cout << "Returning to Main Menu..." << endl;
        break;
    }
}

int main()
{
    int Mchoice;
    vector<Book *> book_list;
    vector<Member *> member_list;
    vector<Issue *> issue_records;
    vector<Copy *> all_copies;
    vector<Payment *> payment_list;

    Menulist();
    while ((Mchoice = ::showMainMenu()) != 0)
    {
        switch (Mchoice)
        {

        case 1:
        {
            Book *b = new Book;
            b->accepBookRecord();
            book_list.push_back(b);
        }
        break;

        case 2:
        {
            manageCopies(book_list, all_copies);
            break;
        }
        break;

        case 3:
        {
            Member *m = new Member;
            m->acceptMember();
            member_list.push_back(m);
        }
        break;

        case 4:
        {
            issueBook(book_list, member_list, issue_records);
        }
        break;

        case 5:
        {
            returnBook(issue_records, all_copies);
            break;
        }

        case 6: // Payment
        {
            processPayment(member_list, payment_list);
            break;
        }

        case 7: // Reports
        {
            generateReports(book_list, member_list, issue_records);
            break;
        }
        }
    }
    return 0;
}
