/*
Requirements (at least):
1) 1 Base class -> Concert, Ticket
2) 2 Derived class -> StandardTicket, VIPTicket
3) 1 object, 1 array of objects ->
4) 1 default constructor, 1 parameterized constructor, 1 copy constructor
5) 1 destructor
6) 1 friend function/1 friend class
7) 1 overloaded function, 1 overloaded operator
8) new and delete
9) -> / (*).
10) CRUD

Main menu:
1) Add -> addConcertMenu(), bookTicketMenu()
2) Edit -> updateConcertMenu
3) Delete -> cancelConcertMenu()
4) Display -> viewConcertMenu(), viewTicketMenu()
- Input validation
- Loop until exit
 */

#include <fstream> // ifstream, ofstream
#include <iomanip>
#include <iostream> // cout, cin
#include <sstream>
#include <string> // string

using namespace std;

class Concert {
  private:
    int id, capacity, ticketsSold;
    string title, artist, date;
    float basePrice, VIPRate;

  public:
    // Default constructor with initialization list
    Concert() : id(0), title(""), artist(""), date(""), capacity(0), ticketsSold(0), basePrice(0.0), VIPRate(1.5) {
    }

    // Parameterized constructor
    Concert(int id, string title, string artist, string date, int capacity, int ticketsSold, float basePrice, float VIPRate) {
      this->id = id;
      this->title = title;
      this->artist = artist;
      this->date = date;
      this->capacity = capacity;
      this->ticketsSold = ticketsSold;
      this->basePrice = basePrice;
      this->VIPRate = VIPRate;
    }

    // Getters
    int getId() {
      return id;
    }
    string getTitle() {
      return title;
    }
    string getArtist() {
      return artist;
    }
    string getDate() {
      return date;
    }
    int getCapacity() {
      return capacity;
    }
    int getTicketsSold() {
      return ticketsSold;
    }
    float getBasePrice() {
      return basePrice;
    }
    float getVIPRate() {
      return VIPRate;
    }
    // Setters
    void setTitle(string title) {
      this->title = title;
    }
    void setArtist(string artist) {
      this->artist = artist;
    }
    void setDate(string date) {
      this->date = date;
    }
    void setCapacity(int capacity) {
      this->capacity = capacity;
    }
    void setBasePrice(float basePrice) {
      this->basePrice = basePrice;
    }
    void setVIPRate(float VIPRate) {
      this->VIPRate = VIPRate;
    }
};

class Ticket {
  protected:
    int ticketId, concertId;
    string buyerName;
    float basePrice;

  public:
    // Constructors
    Ticket() : ticketId(0), concertId(0), buyerName(""), basePrice(0.0) {
    }

    Ticket(int ticketId, int concertId, string buyerName, float basePrice)
        : ticketId(ticketId), concertId(concertId), buyerName(buyerName), basePrice(basePrice) {
    }

    // Getters
    int getTicketId() {
      return ticketId;
    }
    int getConcertId() {
      return concertId;
    }
    string getBuyerName() {
      return buyerName;
    }
    float getBasePrice() {
      return basePrice;
    }
};

class StandardTicket : public Ticket {};

class VIPTicket : public Ticket {
  private:
    float VIPRate, VIPPrice;

  public:
    VIPTicket(int ticketId, int concertId, string buyerName, float basePrice, float VIPRate)
        : Ticket(ticketId, concertId, buyerName, basePrice), VIPRate(VIPRate) {
      VIPPrice = basePrice * VIPPrice;
    }
};

// Utils / Helper functions
void clearScreen() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

void pressEnterToReturn() {
  cout << "\nPress enter to return...";
  string str;
  getline(cin, str);
  return;
}

// Validation functions
int getValidatedInt(string prompt, int min = -1, int max = -1) {
  int input;

  while (true) {
    cout << prompt;
    if (!(cin >> input)) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Invalid input. Please enter a whole number.\n";
      continue;
    }
    cin.ignore(10000, '\n');

    // If there's range
    if (min != -1 && input < min) {
      cout << "Input must be at least " << min << ".\n";
    } else if (max != -1 && input > max) {
      cout << "Input must be at most " << max << ".\n";
    } else {
      return input;
    }
  }
}

float getValidatedFloat(string prompt, int min = -1.0, int max = -1.0) {
  float input;

  while (true) {
    cout << prompt;
    if (!(cin >> input)) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Invalid input. Please enter a number.\n";
      continue;
    }
    cin.ignore(10000, '\n');

    // If there's range
    if (min != -1.0 && input < min) {
      cout << "Input must be at least " << min << ".\n";
    } else if (max != -1.0 && input > max) {
      cout << "Input must be at most " << max << ".\n";
    } else {
      return input;
    }
  }
}

string getValidatedString(string prompt) {
  string input;

  while (true) {
    cout << prompt;
    getline(cin, input);

    if (input.empty()) {
      cout << "Input cannot be empty. Please try again.\n";
    } else if (input.find(',') != string::npos) {
      cout << "Commas (,) are not allowed (used for CSV formatting). Please try again.\n";
    } else {
      return input;
    }
  }
}

string getValidatedDate(string prompt) {
  string input;

  while (true) {
    cout << prompt;
    getline(cin, input);

    // Check exact lenght and dash positions (YYYY-MM-DD)
    if (input.length() != 10 || input[4] != '-' || input[7] != '-') {
      cout << "Invalid format. Please use YYYY-MM-DD (e.g. 2026-06-22).\n";
      continue;
    }

    // Check all other char are digits
    bool allDigits = true;
    for (int i = 0; i < 10; i++) {
      if (i == 4 || i == 7) continue; // dashes
      if (!isdigit(input[i])) {
        allDigits = false;
        break;
      }
    }
    if (!allDigits) {
      cout << "Invalid date. Year, month and day must be numbers.\n";
      continue;
    }

    // Get year, month & day
    int year = stoi(input.substr(0, 4));
    int month = stoi(input.substr(5, 2));
    int day = stoi(input.substr(8, 2));

    if (year < 1900 || year > 2100) {
      cout << "Invalid year. Please enter a year between 1900 and 2100.\n";
      continue;
    }
    if (month < 1 || month > 12) {
      cout << "Invalid month. Please enter a month between 01 and 12.\n";
      continue;
    }

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (isLeap) daysInMonth[2] = 29;

    if (day < 1 || day > daysInMonth[month]) {
      cout << "Invalid day for the selected month.\n";
      continue;
    }

    // After checking
    return input;
  }
}

// Load and save data functions
int getTotalConcerts() {
  int totalConcerts = 0;
  string line = "";

  ifstream concertsFile("concerts.csv");
  if (!concertsFile.is_open()) {
    return 0;
  }

  while (getline(concertsFile, line)) {
    if (!line.empty()) {
      totalConcerts++;
    }
  }

  return totalConcerts;
}

Concert* loadConcertsData(int totalConcerts) {
  if (totalConcerts == 0) return nullptr;

  ifstream concertsFile("concerts.csv");
  if (!concertsFile.is_open()) {
    return nullptr;
  }

  Concert* ptr = new Concert[totalConcerts];
  string line = "";

  for (int i = 0; i < totalConcerts; i++) {
    getline(concertsFile, line);

    stringstream ss(line);
    string idStr, titleStr, artistStr, dateStr, capacityStr, ticketsSoldStr, basePriceStr, VIPRateStr;

    getline(ss, idStr, ',');
    getline(ss, titleStr, ',');
    getline(ss, artistStr, ',');
    getline(ss, dateStr, ',');
    getline(ss, capacityStr, ',');
    getline(ss, ticketsSoldStr, ',');
    getline(ss, basePriceStr, ',');
    getline(ss, VIPRateStr, ',');

    ptr[i] = Concert(stoi(idStr), titleStr, artistStr, dateStr, stoi(capacityStr), stoi(ticketsSoldStr), stof(basePriceStr), stof(VIPRateStr));
  }

  return ptr;
}
// save concerts
void saveConcerts(Concert &concert) {
  // Append a new concert
  ofstream concertsFile("concerts.csv", ios::app);
  if (concertsFile.is_open()) {
    concertsFile << concert.getId() << ',' << concert.getTitle() << ',' << concert.getArtist() << ',' << concert.getDate() << ','
                 << concert.getCapacity() << ',' << concert.getTicketsSold() << ',' << concert.getBasePrice() << ',' << concert.getVIPRate() << '\n';
  }
}

// just save concert for update_concert_menu (i scraed to break something up there)
// function overloading maybe
void saveConcerts_for_update(Concert* concertsPtr, int totalConcerts) {
  ofstream concertsFile("concerts.csv");
  if (concertsFile.is_open()) {
    for (int i = 0; i < totalConcerts; i++) {
      concertsFile << concertsPtr[i].getId() << ',' << concertsPtr[i].getTitle() << ',' << concertsPtr[i].getArtist() << ','
                   << concertsPtr[i].getDate() << ',' << concertsPtr[i].getCapacity() << ',' << concertsPtr[i].getTicketsSold() << ','
                   << concertsPtr[i].getBasePrice() << ',' << concertsPtr[i].getVIPRate() << '\n';
    }
  }
}

// Menu functions
void addConcertMenu(Concert*&concertsPtr, int &totalConcerts) {
  cout << "=== Add Concert Menu ===\n";

  int nextId = 1;
  for (int i = 0; i < totalConcerts; i++) {
    if (concertsPtr[i].getId() >= nextId) {
      nextId = concertsPtr[i].getId() + 1;
    }
  }

  cin.ignore(10000, '\n');

  string title = getValidatedString("Enter concert title: ");
  string artist = getValidatedString("Enter artist name: ");
  string date = getValidatedDate("Enter data (YYYY-MM-DD): ");
  int capacity = getValidatedInt("Enter capacity: ", 0);
  float basePrice = getValidatedFloat("Enter base price: RM", 0.0);
  float VIPRate = getValidatedFloat("Enter VIP ticket rate multiplier (e.g. 1.5): ", 1.0);

  Concert newConcert(nextId, title, artist, date, capacity, 0, basePrice, VIPRate);

  Concert* newPtr = new Concert[totalConcerts + 1];
  for (int i = 0; i < totalConcerts; i++) {
    newPtr[i] = concertsPtr[i];
  }
  newPtr[totalConcerts] = newConcert;

  delete[] concertsPtr;
  concertsPtr = newPtr;
  totalConcerts++;

  saveConcerts(newConcert);
  cout << "\nConcert added successfully!\n";
}

void displayConcertDetails(Concert* concert) {
  int seatsLeft = concert->getCapacity() - concert->getTicketsSold();
  float VIPPrice = concert->getBasePrice() * concert->getVIPRate();

  clearScreen();
  cout << "==============================\n";
  cout << '\t' << concert->getTitle() << '\n';
  cout << "==============================\n";
  cout << "ID\t\t : " << concert->getId() << '\n';
  cout << "Artist\t\t : " << concert->getArtist() << '\n';
  cout << "Date\t\t : " << concert->getDate() << '\n';
  cout << "Seats Left\t : " << seatsLeft << " / " << concert->getCapacity() << '\n';
  cout << "Standard ticket\t : RM" << concert->getBasePrice() << '\n';
  cout << "VIP ticket (" << concert->getVIPRate() << "x): RM" << VIPPrice << '\n';
}

void viewConcertMenu(Concert* concertsPtr, int &totalConcerts) {
  cout << "=== View Concert Menu ===\n";

  if (totalConcerts == 0) {
    cout << "No concerts available.\n";
    pressEnterToReturn();
  }

  for (int i = 0; i < totalConcerts; i++) {
    int seatsLeft = concertsPtr[i].getCapacity() - concertsPtr[i].getTicketsSold();
    cout << i + 1 << ") " << concertsPtr[i].getTitle() << " [" << seatsLeft << " / " << concertsPtr[i].getCapacity() << " seats left]\n";
  }

  int choice = getValidatedInt("Select a concert to display: ", 0, totalConcerts);
  if (choice == 0) return;

  int idx = choice - 1;
  int seatsLeft = concertsPtr[idx].getCapacity() - concertsPtr[idx].getTicketsSold();
  float VIPPrice = concertsPtr[idx].getBasePrice() * concertsPtr[idx].getVIPRate();

  clearScreen();
  cout << "==============================\n";
  cout << '\t' << concertsPtr[idx].getTitle() << '\n';
  cout << "==============================\n";
  cout << "Artist\t\t : " << concertsPtr[idx].getArtist() << '\n';
  cout << "Date\t\t : " << concertsPtr[idx].getDate() << '\n';
  cout << "Seats Left\t : " << seatsLeft << " / " << concertsPtr[idx].getCapacity() << '\n';
  cout << "Standard ticket\t : RM" << concertsPtr[idx].getBasePrice() << '\n';
  cout << "VIP ticket (" << concertsPtr[idx].getVIPRate() << "x): RM" << VIPPrice << '\n';
  pressEnterToReturn();
}

void searchConcertMenu(Concert* concertsPtr, int &totalConcerts) {
  cout << "=== Super Search Concert Menu  🔋===\n";
  bool check_search = false;
  std::cout << R"( ____  __    ___  ____ 
( ___)/__\  / __)(_  _)
 )__)/(__)\ \__ \  )(  
(__)(__)(__)(___/ (__) )"
            << '\n';
  // check if there is a total concert is exist or else error
  if (totalConcerts == 0) {
    cout << "No concert available.\n";
    pressEnterToReturn();
    return;
  }
  cin.ignore(10000, '\n');
  do {
    /* code */

    cout << "Search by ID, artist, or title\n";
    string searchforwhat = getValidatedString("Search here: ");
    // needed a lower here (less important)

    int matchCount = 0;
    int* matches = new int[totalConcerts];

    for (int i = 0; i < totalConcerts; i++) {
      bool matchid = (searchforwhat == to_string(concertsPtr[i].getId()));
      bool matchtitle = (searchforwhat == concertsPtr[i].getTitle());
      bool matchartist = (searchforwhat == concertsPtr[i].getArtist());
      if (matchartist || matchid || matchtitle) {
        matches[matchCount++] = i;
        check_search = true;
      }
    }

    if (matchCount == 0) {
      cout << "No matching concerts found.\n";
      cout << "Type 0 to exit"<<endl;
      delete[] matches;

      continue;
      ;
    }
    cout << "\nMatching concerts:\n";
    for (int i = 0; i < matchCount; i++) {
      Concert* concertdetails = &concertsPtr[matches[i]];
      int seatsLeft = concertdetails->getCapacity() - concertdetails->getTicketsSold();
      cout << i + 1 << ") [ID " << concertdetails->getId() << "] " << concertdetails->getTitle() << " - " << concertdetails->getArtist() << " ["
           << seatsLeft << " / " << concertdetails->getCapacity() << " seats left]\n";
    }

    delete[] matches;

  } while (!check_search);
  pressEnterToReturn();
}

void updateConcertMenu(Concert* concertsPtr, int &totalConcerts) {
  cout << "=== Update Concert Menu ===\n";
  // validation
  if (totalConcerts == 0) {
    cout << "No concert available.\n";
    cin.ignore(10000, '\n');
    pressEnterToReturn();
    return;
  }
  // Print all of the concert
  for (int i = 0; i < totalConcerts; i++) {
    cout << "\033[32m"; // Green color text
    cout << left << setw(4) << (to_string(i + 1) + ".") << setw(25) << concertsPtr[i].getTitle() << "\033[34m"<< "| "<< "\033[33m"<< concertsPtr[i].getArtist();
    cout << "\033[0m" << '\n'; // Reset color back to normal
  }
  // get choice
  int choice = getValidatedInt("\nSelect a concert to update (0 to cancel): ", 0, totalConcerts);
  if (choice == 0) return;
  //select concert
  Concert* concert = &concertsPtr[choice - 1];
  //edit item select and edit 
  while (true) {
    displayConcertDetails(concert);
    cout << "\n1) Title\n2) Artist\n3) Date\n4) Capacity\n5) Base Price\n6) VIP Rate\n0) Save & Return\n";
    int field = getValidatedInt("Select field to update: ", 0, 6);

    if (field == 0) break;
    switch (field) {
      case 1: concert->setTitle(getValidatedString("New title: ")); break;
      case 2: concert->setArtist(getValidatedString("New artist: ")); break;
      case 3: concert->setDate(getValidatedDate("New date (YYYY-MM-DD): ")); break;
      case 4: concert->setCapacity(getValidatedInt("New capacity: ", concert->getTicketsSold())); break;
      case 5: concert->setBasePrice(getValidatedFloat("New base price: RM", 0)); break;
      case 6: concert->setVIPRate(getValidatedFloat("New VIP rate: ", 1)); break;
    }
  }

  saveConcerts_for_update(concertsPtr, totalConcerts);
}

void cancelConcertMenu() {
  cout << "=== Cancel Concert Menu ===\n";
}

void bookTicketMenu() {
  cout << "\nBook ticket\n";
}

void viewTicketMenu() {
  cout << "\nView/Cancel ticket booking\n";
}

int main() {
  int totalConcerts = getTotalConcerts();
  Concert* concertsPtr = loadConcertsData(totalConcerts);

  string menuOpts[] = {
    "Add concert",
    "View concert",
    "Search concert",
    "Update concert",
    "Cancel concert",
    "Book ticket",
    "View/Cancel ticket booking",
    "Exit",
  };

  const int menuOptsNum = sizeof(menuOpts) / sizeof(menuOpts[0]);
  int choice = 0;
  char input;
  bool isRunning = true;

  while (isRunning) {
    cout << "-----------------------------------\n";
    cout << "\tCONCERT TICKET MENU\n";
    cout << "-----------------------------------\n";

    // Print menu options
    for (int i = 0; i < menuOptsNum; i++) {
      if (i == choice) {
        // Selected row
        cout << "\033[32m"; // Green color text
        cout << "-> " << i + 1 << ") " << menuOpts[i];
        cout << "\033[0m" << '\n'; // Reset color back to normal
      } else {
        // Unselected row
        cout << "   " << i + 1 << ") " << menuOpts[i] << '\n';
      }
    }

    cout << "\nW/S = Up/Down | E = Confirm | Q = Quit\n";
    cout << "Input: ";
    cin >> input;

    if (input == 'w' || input == 'W') { // "W" to move up
      choice = (choice - 1 + menuOptsNum) % menuOptsNum;
      clearScreen();

    } else if (input == 's' || input == 'S') { // "S" to move down
      choice = (choice + 1) % menuOptsNum;
      clearScreen();

    } else if (input == 'e' || input == 'E') { // "E" confirm selection
      clearScreen();
      switch (choice) {
        case 0: addConcertMenu(concertsPtr, totalConcerts); break;
        case 1: viewConcertMenu(concertsPtr, totalConcerts); break;
        case 2: searchConcertMenu(concertsPtr, totalConcerts); break;
        case 3: updateConcertMenu(concertsPtr, totalConcerts); break;
        case 4: cancelConcertMenu(); break;
        case 5: bookTicketMenu(); break;
        case 6: viewTicketMenu(); break;
        case 7: isRunning = false; break; // Quit
      }
      clearScreen();

    } else if (input == 'q' || input == 'Q') { // "Q" to quit
      isRunning = false;
      break;

    } else { // Invalid input
      clearScreen();
      cout << "Invalid input. Please try again.\n\n";
      continue;
    }
  }

  // Exiting program
  clearScreen();
  cout << "Exiting program...\n";
  cout << "Thanks for using our app :)\n\n";
  delete[] concertsPtr;
  concertsPtr = nullptr;
}
