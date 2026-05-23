// ============================================================
//   AlphaTech Digital Library Management System
//   File    : home_screen.cpp
//   Purpose : Home screen + full borrow flow with categories
// ============================================================

#include <iostream>
#include <string>
#include <limits>
using namespace std;

// ─────────────────────────────────────────
//  Constants
// ─────────────────────────────────────────
const string ADMIN_USERNAME = "admin";
const string ADMIN_PASSWORD = "1234";

const int NUM_CATEGORIES    = 5;
const int BOOKS_PER_CAT     = 7;    // initial books loaded per category
const int MAX_BOOKS_PER_CAT = 15;   // max books allowed per category (room to add)
const int MAX_RECORDS       = 100;

// ─────────────────────────────────────────
//  Book catalogue  (5 categories x 7 books)
//  bookId format : CAT_CODE + 3-digit number
//    AC = Academic | SP = Spiritual | PH = Philosophy
//    PS = Psychology | SF = Science Fiction
// ─────────────────────────────────────────
string categoryNames[NUM_CATEGORIES] = {
    "Academic",
    "Spiritual",
    "Philosophy",
    "Psychology",
    "Science Fiction"
};

string bookIds[NUM_CATEGORIES][MAX_BOOKS_PER_CAT] = {
    // Academic
    { "AC001","AC002","AC003","AC004","AC005","AC006","AC007" },
    // Spiritual
    { "SP001","SP002","SP003","SP004","SP005","SP006","SP007" },
    // Philosophy
    { "PH001","PH002","PH003","PH004","PH005","PH006","PH007" },
    // Psychology
    { "PS001","PS002","PS003","PS004","PS005","PS006","PS007" },
    // Science Fiction
    { "SF001","SF002","SF003","SF004","SF005","SF006","SF007" }
};

string bookTitles[NUM_CATEGORIES][MAX_BOOKS_PER_CAT] = {
    // Academic
    {
        "Introduction to Algorithms",
        "Calculus: Early Transcendentals",
        "The Art of Computer Programming",
        "Principles of Physics",
        "Organic Chemistry (Morrison & Boyd)",
        "Engineering Mathematics (Stroud)",
        "Data Structures and Algorithm Analysis"
    },
    // Spiritual
    {
        "The Power of Now",
        "A Return to Love",
        "The Alchemist",
        "Man's Search for Meaning",
        "The Book of Job",
        "Mere Christianity",
        "The Road Less Travelled"
    },
    // Philosophy
    {
        "Meditations – Marcus Aurelius",
        "The Republic – Plato",
        "Critique of Pure Reason – Kant",
        "Thus Spoke Zarathustra – Nietzsche",
        "Being and Time – Heidegger",
        "The Problems of Philosophy – Russell",
        "Nicomachean Ethics – Aristotle"
    },
    // Psychology
    {
        "Thinking, Fast and Slow",
        "The Psychology of Money",
        "Influence: The Psychology of Persuasion",
        "12 Rules for Life – Jordan Peterson",
        "Emotional Intelligence – Daniel Goleman",
        "The Body Keeps the Score",
        "Flow: The Psychology of Optimal Experience"
    },
    // Science Fiction
    {
        "Dune – Frank Herbert",
        "1984 – George Orwell",
        "Brave New World – Aldous Huxley",
        "The Hitchhiker's Guide to the Galaxy",
        "Ender's Game – Orson Scott Card",
        "Foundation – Isaac Asimov",
        "The Martian – Andy Weir"
    }
};

string bookAuthors[NUM_CATEGORIES][MAX_BOOKS_PER_CAT] = {
    // Academic
    { "Cormen et al.","James Stewart","Donald Knuth",
      "Halliday & Resnick","Morrison & Boyd","K.A. Stroud","Mark Weiss" },
    // Spiritual
    { "Eckhart Tolle","Marianne Williamson","Paulo Coelho",
      "Viktor Frankl","Various","C.S. Lewis","M. Scott Peck" },
    // Philosophy
    { "Marcus Aurelius","Plato","Immanuel Kant",
      "Friedrich Nietzsche","Martin Heidegger","Bertrand Russell","Aristotle" },
    // Psychology
    { "Daniel Kahneman","Morgan Housel","Robert Cialdini",
      "Jordan Peterson","Daniel Goleman","Bessel van der Kolk","Mihaly Csikszentmihalyi" },
    // Science Fiction
    { "Frank Herbert","George Orwell","Aldous Huxley",
      "Douglas Adams","Orson Scott Card","Isaac Asimov","Andy Weir" }
};

// Track availability (true = available, false = borrowed)
bool bookAvailable[NUM_CATEGORIES][MAX_BOOKS_PER_CAT];

// Track how many books are actually in each category (starts at BOOKS_PER_CAT)
int bookCount[NUM_CATEGORIES];

// ─────────────────────────────────────────
//  Borrow records  (parallel arrays)
// ─────────────────────────────────────────
string recordVisitorName[MAX_RECORDS];
string recordVisitorId[MAX_RECORDS];
string recordDepartment[MAX_RECORDS];
string recordBookId[MAX_RECORDS];
string recordBookTitle[MAX_RECORDS];
string recordCategory[MAX_RECORDS];
int    totalRecords = 0;

// ─────────────────────────────────────────
//  Complaint records  (parallel arrays)
// ─────────────────────────────────────────
const int MAX_COMPLAINTS = 100;
string complaintVisitorName[MAX_COMPLAINTS];
string complaintVisitorId[MAX_COMPLAINTS];
string complaintBookId[MAX_COMPLAINTS];
string complaintText[MAX_COMPLAINTS];
int    totalComplaints = 0;

// ─────────────────────────────────────────
//  Forward declarations
// ─────────────────────────────────────────
void initializeBooks();
void displayWelcomeBanner();
void displayMainMenu();
void borrowBook();
void returnBook();
void displayLibraryRules();
void getHelp();
void adminLogin();
void adminMenu();
void adminDisplayAllBooks();
void adminSearchBook();
void adminViewBorrowRecords();
void adminViewComplaints();
void adminGenerateReport();
void adminVisitorManagement();
void adminManageCatalogue();
void exitProgram();
void clearScreen();
void pauseScreen();
void printLine(char ch, int length);

// ─────────────────────────────────────────
//  Utility functions
// ─────────────────────────────────────────
void printLine(char ch, int length) {
    for (int i = 0; i < length; i++) cout << ch;
    cout << endl;
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << endl;
    cout << "  Press ENTER to return to the main menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ─────────────────────────────────────────
//  Initialize all books as available
// ─────────────────────────────────────────
void initializeBooks() {
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        bookCount[i] = BOOKS_PER_CAT;          // start with 7 books per category
        for (int j = 0; j < MAX_BOOKS_PER_CAT; j++) {
            if (j < BOOKS_PER_CAT)
                bookAvailable[i][j] = true;    // pre-loaded books are available
            else
                bookAvailable[i][j] = false;   // unused slots default to false
        }
    }
}

// ─────────────────────────────────────────
//  Welcome banner
// ─────────────────────────────────────────
void displayWelcomeBanner() {
    clearScreen();
    printLine('=', 60);
    cout << "||                                                      ||" << endl;
    cout << "||          ALPHATECH DIGITAL LIBRARY                   ||" << endl;
    cout << "||            Library Management System                 ||" << endl;
    cout << "||                                                      ||" << endl;
    printLine('=', 60);
    cout << "  Welcome! Please select an option below to continue." << endl;
    printLine('-', 60);
}

// ─────────────────────────────────────────
//  Main menu
// ─────────────────────────────────────────
void displayMainMenu() {
    cout << endl;
    cout << "                  [ MAIN MENU ]" << endl;
    cout << endl;
    cout << "    1.  Borrow a Book" << endl;
    cout << "    2.  Return a Book" << endl;
    cout << "    3.  Library Rules" << endl;
    cout << "    4.  Get Help" << endl;
    cout << "    5.  Admin / Librarian Login" << endl;
    cout << "    0.  Exit" << endl;
    cout << endl;
    printLine('-', 60);
    cout << "  Enter your choice: ";
}

// ─────────────────────────────────────────
//  Option 1 – Borrow a Book (full flow)
// ─────────────────────────────────────────
void borrowBook() {

    // ── PRE-CHECK: Ask Student ID once, validate format ──────
    clearScreen();
    printLine('=', 60);
    cout << "                  BORROW A BOOK" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  Student ID must be in the format: UGR/XXXX" << endl;
    cout << "  (UGR/ followed by exactly 4 digits, e.g. UGR/1234)" << endl;
    cout << endl;
    cout << "  Enter your Student ID: ";

    string checkId;
    cin >> checkId;

    // ── Validate format: must be "UGR/" + exactly 4 digits ───
    bool validId = true;
    if (checkId.length() != 8) {
        validId = false;
    } else {
        // Check prefix using pointer arithmetic
        string prefix = "UGR/";
        string *prefixPtr = &prefix;
        for (int k = 0; k < 4; k++) {
            if (checkId[k] != (*prefixPtr)[k]) { validId = false; break; }
        }
        // Check that the last 4 characters are all digits
        for (int k = 4; k < 8 && validId; k++) {
            if (checkId[k] < '0' || checkId[k] > '9') validId = false;
        }
    }

    if (!validId) {
        cout << endl;
        printLine('-', 60);
        cout << "  Invalid Student ID format." << endl;
        cout << "  Required format: UGR/ followed by exactly 4 digits." << endl;
        cout << "  Example: UGR/1234" << endl;
        printLine('-', 60);
        pauseScreen();
        return;
    }

    // Search if this visitor already has a borrowed book
    string alreadyBookId    = "";
    string alreadyBookTitle = "";
    for (int i = 0; i < totalRecords; i++) {
        if (recordVisitorId[i] == checkId) {
            alreadyBookId    = recordBookId[i];
            alreadyBookTitle = recordBookTitle[i];
            break;
        }
    }

    // ── Visitor already has a book ────────────────────────────
    if (alreadyBookId != "") {
        cout << endl;
        printLine('-', 60);
        cout << "  ACCESS DENIED" << endl;
        printLine('-', 60);
        cout << "  You currently have a borrowed book:" << endl;
        cout << "  Book ID    : " << alreadyBookId    << endl;
        cout << "  Book Title : " << alreadyBookTitle << endl;
        cout << endl;
        cout << "  You cannot borrow more than one book at a time." << endl;
        cout << "  Please return your current book first." << endl;
        cout << endl;
        printLine('-', 60);
        cout << "  Would you like to submit a complaint?" << endl;
        cout << endl;
        cout << "    1.  Yes, submit a complaint" << endl;
        cout << "    0.  No,  return to main menu" << endl;
        cout << endl;
        cout << "  Enter your choice: ";

        int compChoice;
        if (!(cin >> compChoice) || compChoice != 1) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;  // back to main menu
        }

        // ── Collect complaint details ─────────────────────────
        clearScreen();
        printLine('=', 60);
        cout << "              SUBMIT A COMPLAINT" << endl;
        printLine('=', 60);
        cout << endl;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string compName, compText;

        cout << "  Your Full Name : ";
        getline(cin, compName);

        cout << endl;
        cout << "  Write your complaint below:" << endl;
        cout << "  > ";
        getline(cin, compText);

        if (compName.empty() || compText.empty()) {
            cout << endl;
            cout << "  Complaint cancelled. All fields are required." << endl;
            pauseScreen();
            return;
        }

        // Store complaint
        if (totalComplaints < MAX_COMPLAINTS) {
            complaintVisitorName[totalComplaints] = compName;
            complaintVisitorId[totalComplaints]   = checkId;
            complaintBookId[totalComplaints]      = alreadyBookId;
            complaintText[totalComplaints]        = compText;
            totalComplaints++;
        }

        // Complaint confirmation
        cout << endl;
        printLine('=', 60);
        cout << "           COMPLAINT SUBMITTED" << endl;
        printLine('=', 60);
        cout << endl;
        cout << "  Name       : " << compName   << endl;
        cout << "  Student ID : " << checkId    << endl;
        cout << "  Book ID    : " << alreadyBookId << endl;
        cout << endl;
        cout << "  Your complaint has been recorded." << endl;
        cout << "  The librarian will review it shortly." << endl;
        printLine('=', 60);

        pauseScreen();
        return;  // exit to main menu
    }

    // ── HOW TO BROWSE? ────────────────────────────────────────
    clearScreen();
    printLine('=', 60);
    cout << "                  BORROW A BOOK" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  Student ID : " << checkId << "  (verified)" << endl;
    cout << endl;
    cout << "  How would you like to find a book?" << endl;
    cout << endl;
    cout << "    1.  Search by Book ID  (I already know the ID)" << endl;
    cout << "    2.  Browse by Category (show me the catalogue)" << endl;
    cout << "    0.  Cancel – Return to Main Menu" << endl;
    cout << endl;
    printLine('-', 60);
    cout << "  Enter choice: ";

    int browseChoice;
    if (!(cin >> browseChoice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input." << endl;
        pauseScreen();
        return;
    }

    if (browseChoice == 0) return;

    if (browseChoice != 1 && browseChoice != 2) {
        cout << endl;
        cout << "  Invalid choice. Please enter 0, 1, or 2." << endl;
        pauseScreen();
        return;
    }

    // ── SEARCH BY BOOK ID path ────────────────────────────────
    if (browseChoice == 1) {
        clearScreen();
        printLine('=', 60);
        cout << "                  BORROW A BOOK" << endl;
        cout << "              Search by Book ID" << endl;
        printLine('=', 60);
        cout << endl;
        cout << "  Enter the Book ID you want to borrow: ";

        string searchBookId;
        cin >> searchBookId;

        // Convert input to uppercase for case-insensitive match
        string searchUpper = searchBookId;
        for (int k = 0; k < (int)searchUpper.size(); k++)
            searchUpper[k] = toupper(searchUpper[k]);

        // Scan all categories using a pointer to locate the book
        int foundCat  = -1, foundBook = -1;
        for (int i = 0; i < NUM_CATEGORIES && foundCat == -1; i++) {
            string *idPtr = bookIds[i];
            for (int j = 0; j < bookCount[i]; j++) {
                string idUpper = *(idPtr + j);
                for (int k = 0; k < (int)idUpper.size(); k++)
                    idUpper[k] = toupper(idUpper[k]);
                if (idUpper == searchUpper) {
                    foundCat  = i;
                    foundBook = j;
                    break;
                }
            }
        }

        if (foundCat == -1) {
            cout << endl;
            printLine('-', 60);
            cout << "  No book found with ID: \"" << searchBookId << "\"." << endl;
            cout << "  Please check the ID and try again, or use Browse by Category." << endl;
            printLine('-', 60);
            pauseScreen();
            return;
        }

        // Show found book details
        cout << endl;
        printLine('-', 60);
        cout << "  Book Found!" << endl;
        printLine('-', 60);
        cout << "  Book ID   : " << bookIds[foundCat][foundBook]     << endl;
        cout << "  Title     : " << bookTitles[foundCat][foundBook]  << endl;
        cout << "  Author    : " << bookAuthors[foundCat][foundBook] << endl;
        cout << "  Category  : " << categoryNames[foundCat]          << endl;
        cout << "  Status    : "
             << (bookAvailable[foundCat][foundBook] ? "Available" : "Currently Borrowed")
             << endl;
        printLine('-', 60);

        if (!bookAvailable[foundCat][foundBook]) {
            cout << endl;
            cout << "  Sorry, this book is currently borrowed." << endl;
            cout << "  Please try another book or browse by category." << endl;
            pauseScreen();
            return;
        }

        cout << endl;
        cout << "  Would you like to borrow this book?" << endl;
        cout << "    1. Yes, borrow it    0. Cancel" << endl;
        cout << "  Enter choice: ";

        int confirmBorrow;
        if (!(cin >> confirmBorrow) || confirmBorrow != 1) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << endl;
            cout << "  Borrow cancelled." << endl;
            pauseScreen();
            return;
        }

        // ── Collect student details then store record ─────────
        clearScreen();
        printLine('=', 60);
        cout << "                  BORROW A BOOK" << endl;
        cout << "              Your Information" << endl;
        printLine('=', 60);
        cout << endl;
        cout << "  Selected Book  : " << bookTitles[foundCat][foundBook]  << endl;
        cout << "  Book ID        : " << bookIds[foundCat][foundBook]     << endl;
        cout << "  Author         : " << bookAuthors[foundCat][foundBook] << endl;
        cout << "  Category       : " << categoryNames[foundCat]          << endl;
        cout << endl;
        printLine('-', 60);
        cout << "  Student ID     : " << checkId << "  (verified)" << endl;
        cout << endl;
        cout << "  Please enter your remaining details:" << endl;
        cout << endl;

        string sName, sDept;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "  Full Name      : ";
        getline(cin, sName);

        cout << "  Department     : ";
        getline(cin, sDept);

        if (sName.empty() || sDept.empty()) {
            cout << endl;
            cout << "  All fields are required. Borrow request cancelled." << endl;
            pauseScreen();
            return;
        }

        if (totalRecords >= MAX_RECORDS) {
            cout << endl;
            cout << "  Borrow records are full. Please contact the librarian." << endl;
            pauseScreen();
            return;
        }

        // Store record and mark book borrowed
        recordVisitorName[totalRecords] = sName;
        recordVisitorId[totalRecords]   = checkId;
        recordDepartment[totalRecords]  = sDept;
        recordBookId[totalRecords]      = bookIds[foundCat][foundBook];
        recordBookTitle[totalRecords]   = bookTitles[foundCat][foundBook];
        recordCategory[totalRecords]    = categoryNames[foundCat];
        totalRecords++;
        bookAvailable[foundCat][foundBook] = false;

        // Confirmation receipt
        cout << endl;
        printLine('=', 60);
        cout << "           BORROW REQUEST CONFIRMED" << endl;
        printLine('=', 60);
        cout << endl;
        cout << "  Student Name   : " << sName    << endl;
        cout << "  Student ID     : " << checkId  << endl;
        cout << "  Department     : " << sDept    << endl;
        cout << endl;
        cout << "  Book Title     : " << bookTitles[foundCat][foundBook]  << endl;
        cout << "  Book ID        : " << bookIds[foundCat][foundBook]     << endl;
        cout << "  Category       : " << categoryNames[foundCat]          << endl;
        cout << "  Borrowing Limit: 14 days" << endl;
        cout << endl;
        printLine('-', 60);
        cout << "  Please collect your book from the front desk." << endl;
        cout << "  Keep your Book ID safe for returning: "
             << bookIds[foundCat][foundBook] << endl;
        printLine('=', 60);

        pauseScreen();
        return;   // done — skip the browse-by-category path below
    }

    // ── STEP 1: Choose category (browse path) ────────────────
    clearScreen();
    printLine('=', 60);
    cout << "                  BORROW A BOOK" << endl;
    cout << "              Step 1 of 3 : Select Category" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  Please choose a book category:" << endl;
    cout << endl;

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        cout << "    " << (i + 1) << ".  " << categoryNames[i] << endl;
    }
    cout << "    0.  Cancel – Return to Main Menu" << endl;
    cout << endl;
    printLine('-', 60);
    cout << "  Enter category choice: ";

    int catChoice;
    if (!(cin >> catChoice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input." << endl;
        pauseScreen();
        return;
    }

    if (catChoice == 0) return;  // back to main menu

    if (catChoice < 1 || catChoice > NUM_CATEGORIES) {
        cout << endl;
        cout << "  Invalid category. Please enter a number between 1 and "
             << NUM_CATEGORIES << "." << endl;
        pauseScreen();
        return;
    }

    int catIndex = catChoice - 1;  // convert to 0-based index

    // ── STEP 2: Choose a book from category ──────────────────
    clearScreen();
    printLine('=', 60);
    cout << "                  BORROW A BOOK" << endl;
    cout << "              Step 2 of 3 : Select a Book" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  Category : " << categoryNames[catIndex] << endl;
    cout << endl;
    cout << "  No.  Book ID   Title                              Author" << endl;
    printLine('-', 60);

    bool anyAvailable = false;
    for (int j = 0; j < bookCount[catIndex]; j++) {
        string status = bookAvailable[catIndex][j] ? "  " : "[BORROWED]";
        cout << "  " << (j + 1) << ".  "
             << bookIds[catIndex][j] << "  ";

        // Truncate long titles for clean display
        string title = bookTitles[catIndex][j];
        if (title.length() > 30) title = title.substr(0, 27) + "...";
        while ((int)title.length() < 30) title += " ";
        cout << title << "  ";

        string author = bookAuthors[catIndex][j];
        if (author.length() > 18) author = author.substr(0, 15) + "...";
        cout << author;

        if (!bookAvailable[catIndex][j]) cout << "  [BORROWED]";
        cout << endl;

        if (bookAvailable[catIndex][j]) anyAvailable = true;
    }

    cout << "  0.  Cancel – Return to Main Menu" << endl;
    cout << endl;

    if (!anyAvailable) {
        printLine('-', 60);
        cout << "  All books in this category are currently borrowed." << endl;
        cout << "  Please try another category or check back later." << endl;
        pauseScreen();
        return;
    }

    printLine('-', 60);
    cout << "  Enter book number: ";

    int bookChoice;
    if (!(cin >> bookChoice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input." << endl;
        pauseScreen();
        return;
    }

    if (bookChoice == 0) return;

    if (bookChoice < 1 || bookChoice > bookCount[catIndex]) {
        cout << endl;
        cout << "  Invalid selection. Please enter a number between 1 and "
             << bookCount[catIndex] << "." << endl;
        pauseScreen();
        return;
    }

    int bookIndex = bookChoice - 1;

    if (!bookAvailable[catIndex][bookIndex]) {
        cout << endl;
        cout << "  Sorry, this book is currently borrowed." << endl;
        cout << "  Please select another book." << endl;
        pauseScreen();
        return;
    }

    // ── STEP 3: Student information ───────────────────────────
    clearScreen();
    printLine('=', 60);
    cout << "                  BORROW A BOOK" << endl;
    cout << "            Step 3 of 3 : Your Information" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  Selected Book  : " << bookTitles[catIndex][bookIndex] << endl;
    cout << "  Book ID        : " << bookIds[catIndex][bookIndex] << endl;
    cout << "  Author         : " << bookAuthors[catIndex][bookIndex] << endl;
    cout << "  Category       : " << categoryNames[catIndex] << endl;
    cout << endl;
    printLine('-', 60);
    cout << "  Student ID     : " << checkId << "  (verified)" << endl;
    cout << endl;
    cout << "  Please enter your remaining details:" << endl;
    cout << endl;

    string visitorName, department;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "  Full Name      : ";
    getline(cin, visitorName);

    cout << "  Department     : ";
    getline(cin, department);

    // Validate not empty
    if (visitorName.empty() || department.empty()) {
        cout << endl;
        cout << "  All fields are required. Borrow request cancelled." << endl;
        pauseScreen();
        return;
    }

    // Use checkId as the confirmed student ID
    string visitorId = checkId;

    // Check record capacity
    if (totalRecords >= MAX_RECORDS) {
        cout << endl;
        cout << "  Borrow records are full. Please contact the librarian." << endl;
        pauseScreen();
        return;
    }

    // ── Store the record ──────────────────────────────────────
    recordVisitorName[totalRecords] = visitorName;
    recordVisitorId[totalRecords]   = visitorId;
    recordDepartment[totalRecords]  = department;
    recordBookId[totalRecords]      = bookIds[catIndex][bookIndex];
    recordBookTitle[totalRecords]   = bookTitles[catIndex][bookIndex];
    recordCategory[totalRecords]    = categoryNames[catIndex];
    totalRecords++;

    // Mark book as borrowed
    bookAvailable[catIndex][bookIndex] = false;

    // ── Confirmation receipt ──────────────────────────────────
    cout << endl;
    printLine('=', 60);
    cout << "           BORROW REQUEST CONFIRMED" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  Student Name   : " << visitorName << endl;
    cout << "  Student ID     : " << visitorId   << endl;
    cout << "  Department     : " << department  << endl;
    cout << endl;
    cout << "  Book Title     : " << bookTitles[catIndex][bookIndex] << endl;
    cout << "  Book ID        : " << bookIds[catIndex][bookIndex]    << endl;
    cout << "  Category       : " << categoryNames[catIndex]         << endl;
    cout << "  Borrowing Limit: 14 days" << endl;
    cout << endl;
    printLine('-', 60);
    cout << "  Please collect your book from the front desk." << endl;
    cout << "  Keep your Book ID safe for returning: "
         << bookIds[catIndex][bookIndex] << endl;
    printLine('=', 60);

    pauseScreen();
}

// ─────────────────────────────────────────
//  Option 2 – Return a Book
// ─────────────────────────────────────────
void returnBook() {
    const int MAX_ATTEMPTS = 3;
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        clearScreen();
        printLine('=', 60);
        cout << "                  RETURN A BOOK" << endl;
        printLine('=', 60);
        cout << endl;

        if (attempts > 0) {
            cout << "  Attempt " << (attempts + 1) << " of " << MAX_ATTEMPTS
                 << " – Please re-enter your details." << endl;
            cout << endl;
        }

        // ── Collect visitor details ───────────────────────────
        string visitorName, visitorId, bookId;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "  Full Name  : ";
        getline(cin, visitorName);

        cout << "  Student ID : ";
        getline(cin, visitorId);

        cout << "  Book ID    : ";
        getline(cin, bookId);

        // Validate not empty
        if (visitorName.empty() || visitorId.empty() || bookId.empty()) {
            cout << endl;
            printLine('-', 60);
            cout << "  All fields are required. Please try again." << endl;
            printLine('-', 60);
            attempts++;
            cout << endl;
            cout << "  Press ENTER to continue...";
            cin.get();
            continue;
        }

        // Validate Student ID format: UGR/ + exactly 4 digits
        bool validReturnId = true;
        if (visitorId.length() != 8) {
            validReturnId = false;
        } else {
            string prefix = "UGR/";
            string *prefixPtr = &prefix;
            for (int k = 0; k < 4; k++)
                if (visitorId[k] != (*prefixPtr)[k]) { validReturnId = false; break; }
            for (int k = 4; k < 8 && validReturnId; k++)
                if (visitorId[k] < '0' || visitorId[k] > '9') validReturnId = false;
        }

        if (!validReturnId) {
            cout << endl;
            printLine('-', 60);
            cout << "  Invalid Student ID format." << endl;
            cout << "  Required: UGR/ followed by exactly 4 digits (e.g. UGR/1234)." << endl;
            printLine('-', 60);
            attempts++;
            cout << endl;
            cout << "  Press ENTER to continue...";
            cin.get();
            continue;
        }

        // ── Search borrow records for matching visitorId + bookId ──
        int foundRecord = -1;
        for (int i = 0; i < totalRecords; i++) {
            if (recordVisitorId[i] == visitorId &&
                recordBookId[i]   == bookId) {
                foundRecord = i;
                break;
            }
        }

        // ── No match found ────────────────────────────────────
        if (foundRecord == -1) {
            attempts++;
            cout << endl;
            printLine('-', 60);
            cout << "  No matching borrow record found." << endl;
            cout << "  Please check your Student ID and Book ID." << endl;

            if (attempts < MAX_ATTEMPTS) {
                cout << "  Attempts remaining: " << (MAX_ATTEMPTS - attempts) << endl;
                printLine('-', 60);
                cout << endl;
                cout << "  Press ENTER to try again...";
                cin.get();
            } else {
                cout << endl;
                cout << "  Too many failed attempts." << endl;
                cout << "  Please visit the front desk for assistance." << endl;
                printLine('-', 60);
                pauseScreen();
            }
            continue;
        }

        // ── Match found: mark book as available ───────────────
        for (int i = 0; i < NUM_CATEGORIES; i++) {
            for (int j = 0; j < bookCount[i]; j++) {
                if (bookIds[i][j] == bookId) {
                    bookAvailable[i][j] = true;
                }
            }
        }

        // ── Save confirmation details before removing record ──
        string confirmedName  = recordVisitorName[foundRecord];
        string confirmedId    = recordVisitorId[foundRecord];
        string confirmedDept  = recordDepartment[foundRecord];
        string confirmedTitle = recordBookTitle[foundRecord];
        string confirmedBkId  = recordBookId[foundRecord];
        string confirmedCat   = recordCategory[foundRecord];

        // ── Remove borrow record (left-shift array) ───────────
        for (int i = foundRecord; i < totalRecords - 1; i++) {
            recordVisitorName[i] = recordVisitorName[i + 1];
            recordVisitorId[i]   = recordVisitorId[i + 1];
            recordDepartment[i]  = recordDepartment[i + 1];
            recordBookId[i]      = recordBookId[i + 1];
            recordBookTitle[i]   = recordBookTitle[i + 1];
            recordCategory[i]    = recordCategory[i + 1];
        }
        totalRecords--;

        // ── Return confirmation ───────────────────────────────
        cout << endl;
        printLine('=', 60);
        cout << "               RETURN CONFIRMED" << endl;
        printLine('=', 60);
        cout << endl;
        cout << "  Student Name : " << confirmedName  << endl;
        cout << "  Student ID   : " << confirmedId    << endl;
        cout << "  Department   : " << confirmedDept  << endl;
        cout << endl;
        cout << "  Book Title   : " << confirmedTitle << endl;
        cout << "  Book ID      : " << confirmedBkId  << endl;
        cout << "  Category     : " << confirmedCat   << endl;
        cout << endl;
        cout << "  The book has been successfully returned." << endl;
        cout << "  You may now borrow another book." << endl;
        cout << "  Thank you for using AlphaTech Digital Library!" << endl;
        printLine('=', 60);

        pauseScreen();
        return;   // success – exit function, back to main menu
    }
}

// ─────────────────────────────────────────
//  Option 3 – Library Rules
// ─────────────────────────────────────────
void displayLibraryRules() {
    clearScreen();
    printLine('=', 60);
    cout << "           LIBRARY RULES & POLICIES" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  1. Borrowing another book without returning the current one is not allowed." << endl;
    cout << "  2. The borrowing period is 14 days per book." << endl;
    cout << "  3. Late return fine: 2 ETB per day after due date." << endl;
    cout << "  4. Lost or damaged books must be replaced or paid for." << endl;
    cout << "  5. A valid Student ID is required for all transactions." << endl;
    cout << "  6. Maintain silence and order within the library." << endl;
    cout << "  7. Food and drinks are not permitted inside." << endl;
    cout << "  8. Books must be returned in their original condition." << endl;
    cout << endl;
    printLine('-', 60);
    cout << "  AlphaTech Digital Library reserves the right to update" << endl;
    cout << "  these rules at any time without prior notice." << endl;
    printLine('-', 60);
    pauseScreen();
}

// ─────────────────────────────────────────
//  Option 4 – Get Help
// ─────────────────────────────────────────
void getHelp() {
    clearScreen();
    printLine('=', 60);
    cout << "                HELP & SUPPORT" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  HOW TO BORROW A BOOK:" << endl;
    cout << "  1. Select 'Borrow a Book' from the main menu." << endl;
    cout << "  2. Choose a book category." << endl;
    cout << "  3. Select a book from the list." << endl;
    cout << "  4. Enter your Name, ID, and Department." << endl;
    cout << "  5. Collect your book from the front desk." << endl;
    cout << endl;
    cout << "  HOW TO RETURN A BOOK:" << endl;
    cout << "  1. Select 'Return a Book' from the main menu." << endl;
    cout << "  2. Enter the Book ID printed on your receipt." << endl;
    cout << "  3. Hand the book to the librarian." << endl;
    cout << endl;
    printLine('-', 60);
    cout << "  CONTACT INFORMATION:" << endl;
    cout << "  Email   : library@alphatech.edu.et" << endl;
    cout << "  Phone   : +251 11 123 4567" << endl;
    cout << "  Hours   : Monday - Friday,  8:00 AM - 6:00 PM" << endl;
    cout << "  Address : AlphaTech Campus, Addis Ababa, Ethiopia" << endl;
    printLine('-', 60);
    pauseScreen();
}

// ─────────────────────────────────────────
//  ADMIN – Display All Books
// ─────────────────────────────────────────
void adminDisplayAllBooks() {
    clearScreen();
    printLine('=', 60);
    cout << "              ALL BOOKS IN CATALOGUE" << endl;
    printLine('=', 60);

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        cout << endl;
        cout << "  [ " << categoryNames[i] << " ]" << endl;
        printLine('-', 60);
        cout << "  No.  Book ID   Status      Title" << endl;
        printLine('-', 60);
        for (int j = 0; j < bookCount[i]; j++) {
            string status = bookAvailable[i][j] ? "Available " : "Borrowed  ";
            string title  = bookTitles[i][j];
            if (title.length() > 30) title = title.substr(0, 27) + "...";
            cout << "  " << (j + 1) << ".  "
                 << bookIds[i][j] << "   "
                 << status << "  "
                 << title << endl;
        }
    }
    cout << endl;
    printLine('=', 60);
    pauseScreen();
}

// ─────────────────────────────────────────
//  ADMIN – Search Book
// ─────────────────────────────────────────
void adminSearchBook() {
    clearScreen();
    printLine('=', 60);
    cout << "                  SEARCH BOOK" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  Search by:" << endl;
    cout << "    1.  Book ID" << endl;
    cout << "    2.  Title (keyword)" << endl;
    cout << "    0.  Back" << endl;
    cout << endl;
    cout << "  Enter choice: ";

    int choice;
    if (!(cin >> choice) || choice == 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string keyword;

    if (choice == 1) {
        cout << "  Enter Book ID: ";
        getline(cin, keyword);
    } else if (choice == 2) {
        cout << "  Enter title keyword: ";
        getline(cin, keyword);
    } else {
        cout << "  Invalid choice." << endl;
        pauseScreen();
        return;
    }

    // Convert keyword to lowercase for case-insensitive match
    string kwLower = keyword;
    for (int k = 0; k < (int)kwLower.size(); k++)
        kwLower[k] = tolower(kwLower[k]);

    cout << endl;
    printLine('-', 60);
    cout << "  Search Results for: \"" << keyword << "\"" << endl;
    printLine('-', 60);

    bool found = false;
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        for (int j = 0; j < bookCount[i]; j++) {
            string idLower    = bookIds[i][j];
            string titleLower = bookTitles[i][j];
            for (int k = 0; k < (int)idLower.size();    k++) idLower[k]    = tolower(idLower[k]);
            for (int k = 0; k < (int)titleLower.size(); k++) titleLower[k]  = tolower(titleLower[k]);

            bool match = (choice == 1) ? (idLower == kwLower)
                                       : (titleLower.find(kwLower) != string::npos);
            if (match) {
                found = true;
                cout << "  Book ID   : " << bookIds[i][j]     << endl;
                cout << "  Title     : " << bookTitles[i][j]  << endl;
                cout << "  Author    : " << bookAuthors[i][j] << endl;
                cout << "  Category  : " << categoryNames[i]  << endl;
                cout << "  Status    : " << (bookAvailable[i][j] ? "Available" : "Currently Borrowed") << endl;
                printLine('-', 60);
            }
        }
    }

    if (!found)
        cout << "  No books found matching \"" << keyword << "\"." << endl;

    pauseScreen();
}

// ─────────────────────────────────────────
//  ADMIN – View Borrow Records
// ─────────────────────────────────────────
void adminViewBorrowRecords() {
    clearScreen();
    printLine('=', 60);
    cout << "               ACTIVE BORROW RECORDS" << endl;
    printLine('=', 60);
    cout << endl;

    if (totalRecords == 0) {
        cout << "  No borrow records found." << endl;
        cout << endl;
        printLine('=', 60);
        pauseScreen();
        return;
    }

    for (int i = 0; i < totalRecords; i++) {
        cout << "  Record #" << (i + 1) << endl;
        printLine('-', 60);
        cout << "  Student Name : " << recordVisitorName[i] << endl;
        cout << "  Student ID   : " << recordVisitorId[i]   << endl;
        cout << "  Department   : " << recordDepartment[i]  << endl;
        cout << "  Book ID      : " << recordBookId[i]      << endl;
        cout << "  Book Title   : " << recordBookTitle[i]   << endl;
        cout << "  Category     : " << recordCategory[i]    << endl;
        cout << endl;
    }

    printLine('=', 60);
    cout << "  Total Records : " << totalRecords << endl;
    printLine('=', 60);
    pauseScreen();
}

// ─────────────────────────────────────────
//  ADMIN – View Complaints
// ─────────────────────────────────────────
void adminViewComplaints() {
    clearScreen();
    printLine('=', 60);
    cout << "                  COMPLAINTS" << endl;
    printLine('=', 60);
    cout << endl;

    if (totalComplaints == 0) {
        cout << "  No complaints have been submitted." << endl;
        cout << endl;
        printLine('=', 60);
        pauseScreen();
        return;
    }

    for (int i = 0; i < totalComplaints; i++) {
        cout << "  Complaint #" << (i + 1) << endl;
        printLine('-', 60);
        cout << "  Student Name : " << complaintVisitorName[i] << endl;
        cout << "  Student ID   : " << complaintVisitorId[i]   << endl;
        cout << "  Book ID      : " << complaintBookId[i]      << endl;
        cout << "  Message      : " << complaintText[i]        << endl;
        cout << endl;
    }

    printLine('=', 60);
    cout << "  Total Complaints : " << totalComplaints << endl;
    printLine('=', 60);
    pauseScreen();
}

// ─────────────────────────────────────────
//  ADMIN – Generate Report
// ─────────────────────────────────────────
void adminGenerateReport() {
    clearScreen();
    printLine('=', 60);
    cout << "             LIBRARY REPORT & STATISTICS" << endl;
    printLine('=', 60);
    cout << endl;

    // Count totals
    int totalBooks     = 0;
    int totalBorrowed  = 0;
    int totalAvailable = 0;

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        totalBooks += bookCount[i];
        for (int j = 0; j < bookCount[i]; j++)
            bookAvailable[i][j] ? totalAvailable++ : totalBorrowed++;
    }

    // Overall stats
    cout << "  OVERALL STATISTICS" << endl;
    printLine('-', 60);
    cout << "  Total Books in Library   : " << totalBooks     << endl;
    cout << "  Currently Available      : " << totalAvailable << endl;
    cout << "  Currently Borrowed       : " << totalBorrowed  << endl;
    cout << "  Active Borrow Records    : " << totalRecords   << endl;
    cout << "  Total Complaints         : " << totalComplaints << endl;
    cout << endl;

    // Per-category breakdown
    cout << "  BOOKS BY CATEGORY" << endl;
    printLine('-', 60);
    cout << "  Category          Total   Available   Borrowed" << endl;
    printLine('-', 60);

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        int avail = 0, borrow = 0;
        for (int j = 0; j < bookCount[i]; j++)
            bookAvailable[i][j] ? avail++ : borrow++;

        string catName = categoryNames[i];
        while ((int)catName.length() < 18) catName += " ";
        cout << "  " << catName
             << bookCount[i] << "       "
             << avail        << "           "
             << borrow       << endl;
    }

    cout << endl;
    printLine('=', 60);
    pauseScreen();
}

// ─────────────────────────────────────────
//  ADMIN – Visitor Management
// ─────────────────────────────────────────
void adminVisitorManagement() {
    bool inVisitor = true;

    while (inVisitor) {
        clearScreen();
        printLine('=', 60);
        cout << "             VISITOR MANAGEMENT" << endl;
        printLine('=', 60);
        cout << endl;
        cout << "    1.  View All Visitors (Current Borrowers)" << endl;
        cout << "    2.  Search Visitor by ID" << endl;
        cout << "    3.  Delete Visitor Record" << endl;
        cout << "    0.  Back to Admin Menu" << endl;
        cout << endl;
        printLine('-', 60);
        cout << "  Enter choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) { inVisitor = false; break; }

        // ── 1. View all visitors ──────────────────────────────
        if (choice == 1) {
            clearScreen();
            printLine('=', 60);
            cout << "           ALL CURRENT BORROWERS" << endl;
            printLine('=', 60);
            cout << endl;

            if (totalRecords == 0) {
                cout << "  No students currently have borrowed books." << endl;
            } else {
                for (int i = 0; i < totalRecords; i++) {
                    cout << "  " << (i + 1) << ". "
                         << recordVisitorName[i] << "  |  ID: "
                         << recordVisitorId[i]   << "  |  Dept: "
                         << recordDepartment[i]  << "  |  Book: "
                         << recordBookId[i]      << endl;
                }
            }

            cout << endl;
            printLine('=', 60);
            pauseScreen();
        }

        // ── 2. Search visitor by ID ───────────────────────────
        else if (choice == 2) {
            clearScreen();
            printLine('=', 60);
            cout << "           SEARCH VISITOR BY ID" << endl;
            printLine('=', 60);
            cout << endl;
            cout << "  Enter Student ID: ";

            string searchId;
            cin >> searchId;

            bool found = false;
            for (int i = 0; i < totalRecords; i++) {
                if (recordVisitorId[i] == searchId) {
                    found = true;
                    cout << endl;
                    printLine('-', 60);
                    cout << "  Student Name : " << recordVisitorName[i] << endl;
                    cout << "  Student ID   : " << recordVisitorId[i]   << endl;
                    cout << "  Department   : " << recordDepartment[i]  << endl;
                    cout << "  Book ID      : " << recordBookId[i]      << endl;
                    cout << "  Book Title   : " << recordBookTitle[i]   << endl;
                    cout << "  Category     : " << recordCategory[i]    << endl;
                    printLine('-', 60);
                    break;
                }
            }

            if (!found) {
                cout << endl;
                cout << "  No student found with ID: " << searchId << endl;
            }

            pauseScreen();
        }

        // ── 3. Delete visitor record ──────────────────────────
        else if (choice == 3) {
            clearScreen();
            printLine('=', 60);
            cout << "           DELETE VISITOR RECORD" << endl;
            printLine('=', 60);
            cout << endl;
            cout << "  Enter Student ID to delete: ";

            string delId;
            cin >> delId;

            int foundIdx = -1;
            for (int i = 0; i < totalRecords; i++) {
                if (recordVisitorId[i] == delId) {
                    foundIdx = i;
                    break;
                }
            }

            if (foundIdx == -1) {
                cout << endl;
                cout << "  No record found for Student ID: " << delId << endl;
                pauseScreen();
                continue;
            }

            // Confirm deletion
            cout << endl;
            cout << "  Visitor : " << recordVisitorName[foundIdx] << endl;
            cout << "  Book ID : " << recordBookId[foundIdx]      << endl;
            cout << endl;
            cout << "  Are you sure you want to delete this record?" << endl;
            cout << "    1. Yes, delete    0. Cancel" << endl;
            cout << "  Enter choice: ";

            int confirm;
            if (!(cin >> confirm) || confirm != 1) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "  Deletion cancelled." << endl;
                pauseScreen();
                continue;
            }

            // Mark book as available again
            for (int i = 0; i < NUM_CATEGORIES; i++)
                for (int j = 0; j < bookCount[i]; j++)
                    if (bookIds[i][j] == recordBookId[foundIdx])
                        bookAvailable[i][j] = true;

            // Shift records left to fill the gap
            for (int i = foundIdx; i < totalRecords - 1; i++) {
                recordVisitorName[i] = recordVisitorName[i + 1];
                recordVisitorId[i]   = recordVisitorId[i + 1];
                recordDepartment[i]  = recordDepartment[i + 1];
                recordBookId[i]      = recordBookId[i + 1];
                recordBookTitle[i]   = recordBookTitle[i + 1];
                recordCategory[i]    = recordCategory[i + 1];
            }
            totalRecords--;

            cout << endl;
            printLine('-', 60);
            cout << "  Record deleted successfully." << endl;
            cout << "  The book has been marked as available." << endl;
            printLine('-', 60);
            pauseScreen();
        }

        else {
            cout << "  Invalid choice." << endl;
            pauseScreen();
        }
    }
}

// ─────────────────────────────────────────
//  ADMIN – Manage Catalogue
//  Allows admin to: add a new book slot,
//  remove a book by ID, or change an author.
//  Uses pointers to locate and edit records.
// ─────────────────────────────────────────
void adminManageCatalogue() {
    bool inCatalogue = true;

    while (inCatalogue) {
        clearScreen();
        printLine('=', 60);
        cout << "             MANAGE BOOK CATALOGUE" << endl;
        printLine('=', 60);
        cout << endl;
        cout << "    1.  Add a New Book" << endl;
        cout << "    2.  Remove a Book" << endl;
        cout << "    3.  Change Book Author" << endl;
        cout << "    0.  Back to Admin Menu" << endl;
        cout << endl;
        printLine('-', 60);
        cout << "  Enter choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) { inCatalogue = false; break; }

        // ── 1. Add a new book ─────────────────────────────────
        if (choice == 1) {
            clearScreen();
            printLine('=', 60);
            cout << "              ADD A NEW BOOK" << endl;
            printLine('=', 60);
            cout << endl;

            // Show categories and pick one
            cout << "  Select a category to add the book into:" << endl;
            cout << endl;
            for (int i = 0; i < NUM_CATEGORIES; i++)
                cout << "    " << (i + 1) << ".  " << categoryNames[i] << endl;
            cout << "    0.  Cancel" << endl;
            cout << endl;
            cout << "  Enter category: ";

            int catChoice;
            if (!(cin >> catChoice) || catChoice == 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                pauseScreen();
                continue;
            }
            if (catChoice < 1 || catChoice > NUM_CATEGORIES) {
                cout << "  Invalid category." << endl;
                pauseScreen();
                continue;
            }
            int catIdx = catChoice - 1;

            // Use bookCount to find the next free slot (append to end)
            // Use a pointer to the row for pointer-based writing
            string *idPtr = bookIds[catIdx];
            int newSlot   = bookCount[catIdx];   // next index after last book

            if (newSlot >= MAX_BOOKS_PER_CAT) {
                cout << endl;
                cout << "  This category is full (" << MAX_BOOKS_PER_CAT
                     << " books max). Remove a book first." << endl;
                pauseScreen();
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            string newId, newTitle, newAuthor;

            cout << endl;
            cout << "  New Book ID    (e.g. " << categoryNames[catIdx].substr(0,2)
                 << "00" << (newSlot+1) << "): ";
            getline(cin, newId);

            cout << "  Book Title     : ";
            getline(cin, newTitle);

            cout << "  Author Name    : ";
            getline(cin, newAuthor);

            if (newId.empty() || newTitle.empty() || newAuthor.empty()) {
                cout << endl;
                cout << "  All fields are required. Cancelled." << endl;
                pauseScreen();
                continue;
            }

            // Check that the ID is not already in use (pointer-based scan)
            bool duplicate = false;
            for (int i = 0; i < NUM_CATEGORIES && !duplicate; i++) {
                string *scanPtr = bookIds[i];
                for (int j = 0; j < bookCount[i] && !duplicate; j++)
                    if (*(scanPtr + j) == newId) duplicate = true;
            }

            if (duplicate) {
                cout << endl;
                cout << "  Book ID \"" << newId << "\" already exists. Choose a unique ID." << endl;
                pauseScreen();
                continue;
            }

            // Append using pointers — write into the next free slot
            *(idPtr                       + newSlot) = newId;
            *(bookTitles[catIdx]          + newSlot) = newTitle;
            *(bookAuthors[catIdx]         + newSlot) = newAuthor;
            bookAvailable[catIdx][newSlot]           = true;
            bookCount[catIdx]++;                     // increment live count

            cout << endl;
            printLine('=', 60);
            cout << "  Book added successfully!" << endl;
            printLine('-', 60);
            cout << "  Book ID   : " << newId     << endl;
            cout << "  Title     : " << newTitle  << endl;
            cout << "  Author    : " << newAuthor << endl;
            cout << "  Category  : " << categoryNames[catIdx] << endl;
            cout << "  Status    : Available" << endl;
            printLine('=', 60);
            pauseScreen();
        }

        // ── 2. Remove a book ──────────────────────────────────
        else if (choice == 2) {
            clearScreen();
            printLine('=', 60);
            cout << "              REMOVE A BOOK" << endl;
            printLine('=', 60);
            cout << endl;
            cout << "  Enter the Book ID to remove: ";

            string removeId;
            cin >> removeId;

            // Use pointers to locate the book
            int foundCat = -1, foundBook = -1;
            for (int i = 0; i < NUM_CATEGORIES && foundCat == -1; i++) {
                string *idPtr = bookIds[i];
                for (int j = 0; j < bookCount[i]; j++) {
                    if (*(idPtr + j) == removeId) {
                        foundCat  = i;
                        foundBook = j;
                        break;
                    }
                }
            }

            if (foundCat == -1) {
                cout << endl;
                cout << "  Book ID \"" << removeId << "\" not found." << endl;
                pauseScreen();
                continue;
            }

            // Cannot remove a book that is currently borrowed
            if (!bookAvailable[foundCat][foundBook]) {
                cout << endl;
                cout << "  This book is currently borrowed and cannot be removed." << endl;
                cout << "  Wait for it to be returned first." << endl;
                pauseScreen();
                continue;
            }

            // Confirm
            cout << endl;
            cout << "  Book to remove:" << endl;
            cout << "  ID       : " << bookIds[foundCat][foundBook]     << endl;
            cout << "  Title    : " << bookTitles[foundCat][foundBook]  << endl;
            cout << "  Author   : " << bookAuthors[foundCat][foundBook] << endl;
            cout << "  Category : " << categoryNames[foundCat]          << endl;
            cout << endl;
            cout << "  Confirm removal?  1. Yes    0. Cancel : ";

            int confirm;
            if (!(cin >> confirm) || confirm != 1) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "  Removal cancelled." << endl;
                pauseScreen();
                continue;
            }

            // Shift books left to fill the gap, then decrement bookCount
            for (int j = foundBook; j < bookCount[foundCat] - 1; j++) {
                *(bookIds[foundCat]     + j) = *(bookIds[foundCat]     + j + 1);
                *(bookTitles[foundCat]  + j) = *(bookTitles[foundCat]  + j + 1);
                *(bookAuthors[foundCat] + j) = *(bookAuthors[foundCat] + j + 1);
                bookAvailable[foundCat][j]   = bookAvailable[foundCat][j + 1];
            }
            // Clear the now-unused last slot
            int last = bookCount[foundCat] - 1;
            *(bookIds[foundCat]     + last) = "";
            *(bookTitles[foundCat]  + last) = "";
            *(bookAuthors[foundCat] + last) = "";
            bookAvailable[foundCat][last]   = false;
            bookCount[foundCat]--;

            cout << endl;
            printLine('-', 60);
            cout << "  Book \"" << removeId << "\" has been removed from the catalogue." << endl;
            printLine('-', 60);
            pauseScreen();
        }

        // ── 3. Change book author ─────────────────────────────
        else if (choice == 3) {
            clearScreen();
            printLine('=', 60);
            cout << "             CHANGE BOOK AUTHOR" << endl;
            printLine('=', 60);
            cout << endl;
            cout << "  Enter the Book ID to update: ";

            string updateId;
            cin >> updateId;

            // Use a pointer to find and directly update the author field
            string *foundAuthorPtr = nullptr;
            string  foundTitle     = "";
            for (int i = 0; i < NUM_CATEGORIES && foundAuthorPtr == nullptr; i++) {
                string *idPtr = bookIds[i];
                for (int j = 0; j < bookCount[i]; j++) {
                    if (*(idPtr + j) == updateId) {
                        foundAuthorPtr = &bookAuthors[i][j];  // pointer to author field
                        foundTitle     = bookTitles[i][j];
                        break;
                    }
                }
            }

            if (foundAuthorPtr == nullptr) {
                cout << endl;
                cout << "  Book ID \"" << updateId << "\" not found." << endl;
                pauseScreen();
                continue;
            }

            cout << endl;
            cout << "  Book     : " << foundTitle        << endl;
            cout << "  Current Author : " << *foundAuthorPtr << endl;
            cout << endl;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Enter new author name: ";
            string newAuthor;
            getline(cin, newAuthor);

            if (newAuthor.empty()) {
                cout << "  Author name cannot be empty. Update cancelled." << endl;
                pauseScreen();
                continue;
            }

            // Update directly via pointer — no index needed
            *foundAuthorPtr = newAuthor;

            cout << endl;
            printLine('-', 60);
            cout << "  Author updated successfully!" << endl;
            cout << "  Book     : " << foundTitle    << endl;
            cout << "  New Author : " << *foundAuthorPtr << endl;
            printLine('-', 60);
            pauseScreen();
        }

        else {
            cout << "  Invalid choice." << endl;
            pauseScreen();
        }
    }
}

// ─────────────────────────────────────────
//  ADMIN – Menu
// ─────────────────────────────────────────
void adminMenu() {
    bool inAdmin = true;

    while (inAdmin) {
        clearScreen();
        printLine('=', 60);
        cout << "||                                                      ||" << endl;
        cout << "||           ADMIN / LIBRARIAN PANEL                   ||" << endl;
        cout << "||          AlphaTech Digital Library                  ||" << endl;
        cout << "||                                                      ||" << endl;
        printLine('=', 60);
        cout << endl;
        cout << "    1.  Display All Books" << endl;
        cout << "    2.  Search Book" << endl;
        cout << "    3.  View Borrow Records" << endl;
        cout << "    4.  View Complaints" << endl;
        cout << "    5.  Generate Report" << endl;
        cout << "    6.  Visitor Management" << endl;
        cout << "    7.  Manage Book Catalogue" << endl;
        cout << "    0.  Logout – Return to Home Screen" << endl;
        cout << endl;
        printLine('-', 60);
        cout << "  Enter choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: adminDisplayAllBooks();    break;
            case 2: adminSearchBook();         break;
            case 3: adminViewBorrowRecords();  break;
            case 4: adminViewComplaints();     break;
            case 5: adminGenerateReport();     break;
            case 6: adminVisitorManagement();  break;
            case 7: adminManageCatalogue();    break;
            case 0:
                inAdmin = false;
                cout << endl;
                cout << "  Logged out. Returning to home screen..." << endl;
                pauseScreen();
                break;
            default:
                cout << endl;
                cout << "  Invalid choice. Enter a number between 0 and 7." << endl;
                pauseScreen();
                break;
        }
    }
}

// ─────────────────────────────────────────
//  Option 5 – Admin / Librarian Login
// ─────────────────────────────────────────
void adminLogin() {
    clearScreen();
    printLine('=', 60);
    cout << "           ADMIN / LIBRARIAN LOGIN" << endl;
    printLine('=', 60);
    cout << endl;
    cout << "  Authorized personnel only." << endl;
    cout << endl;

    string username, password;
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;

    while (attempts < MAX_ATTEMPTS) {
        cout << "  Username : ";
        cin >> username;
        cout << "  Password : ";
        cin >> password;

        if (username == ADMIN_USERNAME && password == ADMIN_PASSWORD) {
            cout << endl;
            printLine('-', 60);
            cout << "  Login successful. Welcome, " << username << "!" << endl;
            cout << "  Redirecting to Admin Panel..." << endl;
            printLine('-', 60);
            pauseScreen();
            adminMenu();
            return;
        } else {
            attempts++;
            cout << endl;
            cout << "  Invalid credentials. ";
            if (attempts < MAX_ATTEMPTS)
                cout << "Attempts remaining: " << (MAX_ATTEMPTS - attempts) << endl;
            else
                cout << "Access denied. Too many failed attempts." << endl;
            cout << endl;
        }
    }

    printLine('-', 60);
    pauseScreen();
}

// ─────────────────────────────────────────
//  Option 0 – Exit
// ─────────────────────────────────────────
void exitProgram() {
    clearScreen();
    printLine('=', 60);
    cout << "||                                                      ||" << endl;
    cout << "||   Thank you for using AlphaTech Digital Library!    ||" << endl;
    cout << "||                  Goodbye!                           ||" << endl;
    cout << "||                                                      ||" << endl;
    printLine('=', 60);
    cout << endl;
}

// ─────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────
int main() {
    initializeBooks();

    int choice;
    bool running = true;

    while (running) {
        displayWelcomeBanner();
        displayMainMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << endl;
            cout << "  Invalid input. Please enter a number (0-5)." << endl;
            pauseScreen();
            continue;
        }

        switch (choice) {
            case 1: borrowBook();         break;
            case 2: returnBook();         break;
            case 3: displayLibraryRules(); break;
            case 4: getHelp();            break;
            case 5: adminLogin();         break;
            case 0:
                exitProgram();
                running = false;
                break;
            default:
                cout << endl;
                cout << "  Invalid choice. Enter a number between 0 and 5." << endl;
                pauseScreen();
                break;
        }
    }

    return 0;
}
