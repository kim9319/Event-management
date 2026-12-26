#include <fstream>  // ifstream, ofstream
#include <iomanip>  // setw
#include <iostream> // cout, cin
#include <sstream>  // stringstream
#include <string>   // string

using namespace std;

// Function prototype
void line();

// Classes
class Concert {
  private:
    int id, capacity, ticketsSold;
    string title, artist, date;
    float basePrice, VIPRate;

  public:
    // Default constructor with initialization list
    Concert() : id(0), title(""), artist(""), date(""), capacity(0), ticketsSold(0), basePrice(0.0), VIPRate(1.5) {
    }

    // Parameterized constructor with initialization list
    Concert(int id, string title, string artist, string date, int capacity, int ticketsSold, float basePrice, float VIPRate)
        : id(id), title(title), artist(artist), date(date), capacity(capacity), ticketsSold(ticketsSold), basePrice(basePrice), VIPRate(VIPRate) {
    }

    // Copy constructor
    Concert(const Concert &other) {
      this->id = other.id;
      this->title = other.title;
      this->artist = other.artist;
      this->date = other.date;
      this->capacity = other.capacity;
      this->ticketsSold = other.ticketsSold;
      this->basePrice = other.basePrice;
      this->VIPRate = other.VIPRate;
    }

    // Destructor
    ~Concert() {
    }

    // Friend functions
    friend void printConcertRow(Concert &c);
    friend void displayConcertDetails(Concert &c);

    // Friend classes
    friend class Ticket;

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
    void setTicketsSold(int ticketsSold) {
      this->ticketsSold = ticketsSold;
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

    // Destructor
    virtual ~Ticket() {
    }

    // Virtual functions
    virtual string getTier() {
      return "Standard";
    }

    virtual float getFinalPrice() {
      return basePrice;
    }

    virtual void displayTicket(Concert* concertsPtr, int totalConcerts) {
      string title = "Unknown Concert";
      string artist = "Unknown Artist";
      string date = "N/A";

      for (int i = 0; i < totalConcerts; i++) {
        if (concertsPtr[i].id == concertId) {
          title = concertsPtr[i].title;
          artist = concertsPtr[i].artist;
          date = concertsPtr[i].date;
          break;
        }
      }

      line();
      cout << "Ticket ID  : " << ticketId << '\n'
           << "Concert    : " << title << " - " << artist << '\n'
           << "Date       : " << date << '\n'
           << "Buyer Name : " << buyerName << '\n'
           << "Tier       : " << getTier() << '\n'
           << "Total Price: RM" << fixed << setprecision(2) << getFinalPrice() << '\n';
      line();
    }

    // Overloaded operator
    bool operator==(const Ticket &other) {
      return this->ticketId == other.ticketId;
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

class StandardTicket : public Ticket {
  public:
    // Constructors
    StandardTicket() : Ticket() {
    }

    StandardTicket(int ticketId, int concertId, string buyerName, float basePrice) : Ticket(ticketId, concertId, buyerName, basePrice) {
    }

    // Destructor
    ~StandardTicket() {
    }

    // Getters
    string getTier() {
      return "Standard";
    }

    float getFinalPrice() {
      return basePrice;
    }
};

class VIPTicket : public Ticket {
  private:
    float VIPRate, VIPPrice;

  public:
    // Constructors
    VIPTicket() : Ticket(), VIPRate(1.5), VIPPrice(0.0) {
    }

    VIPTicket(int ticketId, int concertId, string buyerName, float basePrice, float VIPRate)
        : Ticket(ticketId, concertId, buyerName, basePrice), VIPRate(VIPRate) {
      VIPPrice = basePrice * VIPRate;
    }

    // Destructor
    ~VIPTicket() {
    }

    // Getters
    string getTier() {
      return "VIP";
    }

    float getFinalPrice() {
      return VIPPrice;
    }

    void displayTicket(Concert* concertsPtr, int totalConcerts) {
      Ticket::displayTicket(concertsPtr, totalConcerts);
      cout << "VIP Rate   : " << fixed << setprecision(2) << VIPRate << "x\n"
           << "Perks      : Front-row access & backstage pass\n";
      line();
    }
};

// Formatting
void line() {
  cout << "======================================================================\n";
}

void centerText(string text) {
  int dashCount = 70;
  int textLength = text.length();
  int padding = (dashCount - textLength) / 2;

  for (int i = 0; i < padding; i++) {
    cout << " ";
  }
  cout << text;
  for (int i = 0; i < padding; i++) {
    cout << " ";
  }
  cout << '\n';
}

void clearScreen() {
#ifdef _WIN32
  system("cls"); // Runs the Windows Command Prompt 'cls' command
#else
  system("clear"); // Runs the Mac/Linux Terminal 'clear' command
#endif
}

// Utils / Helper functions
void pressEnterToReturn() {
  cout << "\nPress enter to return...";
  string str;
  getline(cin, str);
}

string toLowerStr(string s) {
  for (int i = 0; i < s.length(); i++) {
    s[i] = tolower(s[i]);
  }
  return s;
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

float getValidatedFloat(string prompt, float min = -1.0, float max = -1.0) {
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

char getValidatedChar(string prompt, string validChars = "") {
  string input;

  while (true) {
    cout << prompt;
    getline(cin, input);

    if (input.empty()) {
      cout << "Input cannot be empty. Please try again.\n";
    } else if (input.length() != 1) {
      cout << "Please enter a single character only.\n";
    } else if (!validChars.empty() && toLowerStr(validChars).find(tolower(input[0])) == string::npos) {
      cout << "Invalid choice. Please enter one of [";
      for (int i = 0; i < validChars.length(); i++) {
        cout << validChars[i];
        if (i < validChars.length() - 1) {
          cout << '/';
        }
      }
      cout << "].\n";
    } else {
      return validChars.empty() ? input[0] : toupper(input[0]);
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
// Concerts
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

    // Skip blank lines
    if (line.empty()) {
      i--;
      continue;
    }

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

void appendConcert(Concert &concert) {
  ofstream concertsFile("concerts.csv", ios::app);
  if (concertsFile.is_open()) {
    concertsFile << concert.getId() << ',' << concert.getTitle() << ',' << concert.getArtist() << ',' << concert.getDate() << ','
                 << concert.getCapacity() << ',' << concert.getTicketsSold() << ',' << fixed << setprecision(2) << concert.getBasePrice() << ','
                 << concert.getVIPRate() << '\n';
  }
}

void saveAllConcerts(Concert* concertsPtr, int totalConcerts) {
  ofstream concertsFile("concerts.csv");
  if (concertsFile.is_open()) {
    for (int i = 0; i < totalConcerts; i++) {
      concertsFile << concertsPtr[i].getId() << ',' << concertsPtr[i].getTitle() << ',' << concertsPtr[i].getArtist() << ','
                   << concertsPtr[i].getDate() << ',' << concertsPtr[i].getCapacity() << ',' << concertsPtr[i].getTicketsSold() << ','
                   << concertsPtr[i].getBasePrice() << ',' << concertsPtr[i].getVIPRate() << '\n';
    }
  }
}

// Tickets
int getTotalTickets() {
  int totalTickets = 0;
  string line = "";

  ifstream ticketsFile("tickets.csv");
  if (!ticketsFile.is_open()) {
    return 0;
  }

  while (getline(ticketsFile, line)) {
    if (!line.empty()) {
      totalTickets++;
    }
  }

  return totalTickets;
}

Ticket** loadTicketsData(int totalTickets, Concert* concertsPtr, int totalConcerts) {
  if (totalTickets == 0) return nullptr;

  ifstream ticketsFile("tickets.csv");
  if (!ticketsFile.is_open()) {
    return nullptr;
  }

  Ticket** ptr = new Ticket*[totalTickets]; // Array of Ticket* pointers
  // Each element ptr[i] points to either a StandardTicket object or a VIPTicket object on the heap
  string line = "";

  for (int i = 0; i < totalTickets; i++) {
    getline(ticketsFile, line);

    // Skip blank lines
    if (line.empty()) {
      i--;
      continue;
    }

    stringstream ss(line);
    string ticketIdStr, concertIdStr, buyerNameStr, tierStr, finalPriceStr;

    getline(ss, ticketIdStr, ',');
    getline(ss, concertIdStr, ',');
    getline(ss, buyerNameStr, ',');
    getline(ss, tierStr, ',');
    getline(ss, finalPriceStr, ',');

    int ticketId = stoi(ticketIdStr);
    int concertId = stoi(concertIdStr);
    float finalPrice = stof(finalPriceStr);

    // Find matching concert to get basePrice and VIPRate
    float basePrice = 0.0;
    float VIPRate = 0.0;
    for (int j = 0; j < totalConcerts; j++) {
      if (concertsPtr[j].getId() == concertId) {
        basePrice = concertsPtr[j].getBasePrice();
        VIPRate = concertsPtr[j].getVIPRate();
        break;
      }
    }

    // For each ptr[i] element, store a pointer to a new StandardTicket or VIPTicket object
    if (tierStr == "Standard") {
      ptr[i] = new StandardTicket(ticketId, concertId, buyerNameStr, basePrice);
    } else {
      ptr[i] = new VIPTicket(ticketId, concertId, buyerNameStr, basePrice, VIPRate);
    }
  }

  return ptr;
}

void appendTicket(Ticket* ticket) {
  ofstream ticketsFile("tickets.csv", ios::app);
  if (ticketsFile.is_open()) {
    ticketsFile << ticket->getTicketId() << ',' << ticket->getConcertId() << ',' << ticket->getBuyerName() << ',' << ticket->getTier() << ',' << fixed
                << setprecision(2) << ticket->getFinalPrice() << '\n';
  }
}

void saveAllTickets(Ticket** ticketsPtr, int totalTickets) {
  ofstream ticketsFile("tickets.csv");
  if (ticketsFile.is_open()) {
    for (int i = 0; i < totalTickets; i++) {
      ticketsFile << ticketsPtr[i]->getTicketId() << ',' << ticketsPtr[i]->getConcertId() << ',' << ticketsPtr[i]->getBuyerName() << ','
                  << ticketsPtr[i]->getTier() << ',' << fixed << setprecision(2) << ticketsPtr[i]->getFinalPrice() << '\n';
    }
  }
}

// Menu functions
void addConcertMenu(Concert*&concertsPtr, int &totalConcerts) {
  line();
  centerText("Add Concert Menu");
  line();

  int nextId = 1;
  for (int i = 0; i < totalConcerts; i++) {
    if (concertsPtr[i].getId() >= nextId) {
      nextId = concertsPtr[i].getId() + 1;
    }
  }

  string title = getValidatedString("Enter concert title: ");
  string artist = getValidatedString("Enter artist name: ");
  string date = getValidatedDate("Enter data (YYYY-MM-DD): ");
  int capacity = getValidatedInt("Enter capacity: ", 0);
  float basePrice = getValidatedFloat("Enter base price: RM", 0.0);
  float VIPRate = getValidatedFloat("Enter VIP ticketsPtr[i] rate multiplier (e.g. 1.5): ", 1.0);

  Concert newConcert(nextId, title, artist, date, capacity, 0, basePrice, VIPRate);

  Concert* newPtr = new Concert[totalConcerts + 1];
  for (int i = 0; i < totalConcerts; i++) {
    newPtr[i] = concertsPtr[i];
  }
  newPtr[totalConcerts] = newConcert;

  delete[] concertsPtr;
  concertsPtr = newPtr;
  totalConcerts++;

  appendConcert(newConcert);
  cout << "\nConcert added successfully!\n";
}

void printConcertRow(Concert &c) {
  int seatsLeft = c.capacity - c.ticketsSold;
  float VIPPrice = c.basePrice * c.VIPRate;

  cout << "ID: " << c.id << " | " << c.title << " by " << c.artist << " (" << c.date << ")" << " | Seats Left: " << seatsLeft << "/" << c.capacity
       << " | Base Price: RM" << c.basePrice << " | VIP Price: RM" << VIPPrice << '\n';
}

void displayConcertDetails(Concert &c) {
  int seatsLeft = c.capacity - c.ticketsSold;
  float VIPPrice = c.basePrice * c.VIPRate;

  clearScreen();
  line();
  centerText(c.title);
  line();
  cout << "Artist\t\t : " << c.artist << '\n';
  cout << "Date\t\t : " << c.date << '\n';
  cout << "Seats Left\t : " << seatsLeft << " / " << c.capacity << '\n';
  cout << "Standard ticket\t : RM" << c.basePrice << '\n';
  cout << "VIP ticket (" << c.VIPRate << "x): RM" << VIPPrice << '\n';
}

void viewConcertMenu(Concert* concertsPtr, int totalConcerts) {
  line();
  centerText("View Concert Menu");
  line();

  if (totalConcerts == 0) {
    cout << "No concerts available.\n";
    pressEnterToReturn();
    return;
  }

  for (int i = 0; i < totalConcerts; i++) {
    printConcertRow(concertsPtr[i]);
  }
  cout << "0) Back to Main Menu\n";

  int choice = getValidatedInt("Select a concert to display: ", 0, totalConcerts);
  if (choice == 0) return;

  displayConcertDetails(concertsPtr[choice - 1]);
  pressEnterToReturn();
  return;
}

void searchConcertMenu(Concert* concertsPtr, int totalConcerts) {
  line();
  centerText("Search Concert Menu");
  line();

  if (totalConcerts == 0) {
    cout << "No concerts available.\n";
    pressEnterToReturn();
    return;
  }

  cout << "1) Search by concert ID\n";
  cout << "2) Search by concert name\n";
  cout << "3) Search by artist name\n";
  cout << "4) Search by concert date\n";
  cout << "0) Back to Main Menu\n";

  int choice = getValidatedInt("Enter your choice: ", 0, 4);
  if (choice == 0) return;

  bool found = false;

  if (choice == 1) {
    // Search by concert ID
    int concertId = getValidatedInt("Enter concert ID: ", 1);

    clearScreen();
    for (int i = 0; i < totalConcerts; i++) {
      if (concertsPtr[i].getId() == concertId) {
        printConcertRow(concertsPtr[i]);
        found = true;
        break;
      }
    }

  } else if (choice == 2) {
    // Search by concert name
    string keyword = toLowerStr(getValidatedString("Enter concert name: "));

    clearScreen();
    for (int i = 0; i < totalConcerts; i++) {
      if (toLowerStr(concertsPtr[i].getTitle()).find(keyword) != string::npos) {
        printConcertRow(concertsPtr[i]);
        found = true;
      }
    }

  } else if (choice == 3) {
    // Search by artist name
    string keyword = toLowerStr(getValidatedString("Enter artist name: "));

    clearScreen();
    for (int i = 0; i < totalConcerts; i++) {
      if (toLowerStr(concertsPtr[i].getArtist()).find(keyword) != string::npos) {
        printConcertRow(concertsPtr[i]);
        found = true;
      }
    }

  } else if (choice == 4) {
    // Search by concert date
    string targetDate = getValidatedDate("Enter concert date: ");

    clearScreen();
    for (int i = 0; i < totalConcerts; i++) {
      if (concertsPtr[i].getDate() == targetDate) {
        printConcertRow(concertsPtr[i]);
        found = true;
      }
    }
  }

  if (!found) {
    cout << "\nNo matching concert found.\n";
  }

  pressEnterToReturn();
  return;
}

void updateConcertMenu(Concert* concertsPtr, int totalConcerts) {
  line();
  centerText("Update Concert Menu");
  line();

  if (totalConcerts == 0) {
    cout << "No concerts available.\n";
    pressEnterToReturn();
    return;
  }

  for (int i = 0; i < totalConcerts; i++) {
    cout << "\033[32m"; // Green color text
    cout << left << setw(4) << (to_string(i + 1) + ")") << setw(25) << concertsPtr[i].getTitle() << "\033[34m" << "| " << "\033[33m"
         << concertsPtr[i].getArtist();
    cout << "\033[0m" << '\n'; // Reset color back to normal
  }

  int choice = getValidatedInt("\nSelect a concert to update (0 to cancel): ", 0, totalConcerts);
  if (choice == 0) return;

  Concert tempConcert(concertsPtr[choice - 1]); // Calls copy constructor

  while (true) {
    displayConcertDetails(tempConcert);
    cout << "\n1) Title\n2) Artist\n3) Date\n4) Capacity\n5) Base Price\n6) VIP Rate\n7) Save & Return\n0) Discard Changes & Return\n";
    int field = getValidatedInt("Select field to update: ", 0, 7);

    if (field == 0) {
      cout << "\nChanges discarded.\n";
      pressEnterToReturn();
      return;
    }

    if (field == 7) {
      concertsPtr[choice - 1] = tempConcert;
      saveAllConcerts(concertsPtr, totalConcerts);
      cout << "\nConcert updated successfully!\n";
      pressEnterToReturn();
      return;
    }

    switch (field) {
      case 1: tempConcert.setTitle(getValidatedString("New title: ")); break;
      case 2: tempConcert.setArtist(getValidatedString("New artist: ")); break;
      case 3: tempConcert.setDate(getValidatedDate("New date (YYYY-MM-DD): ")); break;
      case 4: tempConcert.setCapacity(getValidatedInt("New capacity: ", tempConcert.getTicketsSold())); break;
      case 5: tempConcert.setBasePrice(getValidatedFloat("New base price: RM", 0)); break;
      case 6: tempConcert.setVIPRate(getValidatedFloat("New VIP rate: ", 1)); break;
    }
  }
}

void cancelConcertMenu(Concert*&concertsPtr, int &totalConcerts) {
  line();
  centerText("Cancel Concert Menu");
  line();

  if (totalConcerts == 0) {
    cout << "No concerts available.\n";
    pressEnterToReturn();
    return;
  }

  for (int i = 0; i < totalConcerts; i++) {
    printConcertRow(concertsPtr[i]);
  }
  cout << "0) Back to Main Menu\n";

  int choice = getValidatedInt("Select a concert to cancel: ", 0, totalConcerts);
  if (choice == 0) return;

  int idx = choice - 1;
  displayConcertDetails(concertsPtr[idx]);

  // Confirmation
  char confirm = getValidatedChar("Are you sure you want to cancel this concert? (Y/N): ", "YN");

  if (confirm == 'N') {
    cout << "Cancellation aborted.\n";
    pressEnterToReturn();
    return;

  } else if (confirm == 'Y') {
    if (totalConcerts == 1) {
      // 1 -> 0
      delete[] concertsPtr;
      concertsPtr = nullptr;
      totalConcerts = 0;

    } else {
      // normal -> -1
      Concert* newPtr = new Concert[totalConcerts - 1];
      int newIdx = 0;
      for (int i = 0; i < totalConcerts; i++) {
        if (i != idx) {
          newPtr[newIdx] = concertsPtr[i];
          newIdx++;
        }
      }

      delete[] concertsPtr;
      concertsPtr = newPtr;
      totalConcerts--;
    }
  }

  saveAllConcerts(concertsPtr, totalConcerts);
  cout << "\nConcert cancelled successfully!\n";
  pressEnterToReturn();
  return;
}

void bookTicketMenu(Concert* concertsPtr, int totalConcerts, Ticket**&ticketsPtr, int &totalTickets) {
  line();
  centerText("Book Ticket Menu");
  line();

  if (totalConcerts == 0) {
    cout << "No concerts available for booking.\n";
    pressEnterToReturn();
    return;
  }

  // Display available concerts
  for (int i = 0; i < totalConcerts; i++) {
    int seatsLeft = concertsPtr[i].getCapacity() - concertsPtr[i].getTicketsSold();

    cout << i + 1 << ") " << concertsPtr[i].getTitle() << " by " << concertsPtr[i].getArtist() << " (" << concertsPtr[i].getDate() << ") ";

    if (seatsLeft <= 0) {
      cout << "\033[9m[SOLD OUT]\033[0m\n";
    } else {
      cout << " [" << seatsLeft << "/" << concertsPtr[i].getCapacity() << " seats left]\n";
    }
  }
  cout << "0) Back to Main Menu\n";

  int idx = -1;
  while (true) {
    int choice = getValidatedInt("Select a concert to book: ", 0, totalConcerts);
    if (choice == 0) return;

    idx = choice - 1;
    int seatsLeft = concertsPtr[idx].getCapacity() - concertsPtr[idx].getTicketsSold();

    if (seatsLeft <= 0) {
      cout << "That concert is sold out. Please choose another concert or 0 to go back.\n";
    } else {
      break;
    }
  }

  // Booking input
  displayConcertDetails(concertsPtr[idx]);
  string buyerName = getValidatedString("\nEnter your name: ");
  char tierChoice = getValidatedChar("Select ticket tier (S = Standard / V = VIP): ", "SV");

  int nextTicketId = 1;
  for (int i = 0; i < totalTickets; i++) {
    if (ticketsPtr[i]->getTicketId() >= nextTicketId) {
      nextTicketId = ticketsPtr[i]->getTicketId() + 1;
    }
  }

  int concertId = concertsPtr[idx].getId();
  float basePrice = concertsPtr[idx].getBasePrice();
  float VIPRate = concertsPtr[idx].getVIPRate();

  // Create subclass ticket
  Ticket* newTicket = nullptr;
  if (tierChoice == 'S') {
    newTicket = new StandardTicket(nextTicketId, concertId, buyerName, basePrice);
  } else {
    newTicket = new VIPTicket(nextTicketId, concertId, buyerName, basePrice, VIPRate);
  }

  // Resize Ticket** pointer array by +1
  Ticket** newPtr = new Ticket*[totalTickets + 1];
  for (int i = 0; i < totalTickets; i++) {
    newPtr[i] = ticketsPtr[i];
  }
  newPtr[totalTickets] = newTicket;

  delete[] ticketsPtr;
  ticketsPtr = newPtr;
  totalTickets++;

  // Save data
  concertsPtr[idx].setTicketsSold(concertsPtr[idx].getTicketsSold() + 1);
  saveAllConcerts(concertsPtr, totalConcerts);
  appendTicket(newTicket);

  // Result
  cout << "\nTicket booked successfully!\n";
  newTicket->displayTicket(concertsPtr, totalConcerts);
  pressEnterToReturn();
}

void viewTicketMenu(Concert* concertsPtr, int totalConcerts, Ticket** ticketsPtr, int totalTickets) {
  line();
  centerText("View Ticket Menu");
  line();
}

int main() {
  int totalConcerts = getTotalConcerts();
  Concert* concertsPtr = loadConcertsData(totalConcerts);

  int totalTickets = getTotalTickets();
  Ticket** ticketsPtr = loadTicketsData(totalTickets, concertsPtr, totalConcerts);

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
    line();
    centerText("CONCERT TICKET MENU");
    line();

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
    cin.ignore(10000, '\n');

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
        case 4: cancelConcertMenu(concertsPtr, totalConcerts); break;
        case 5: bookTicketMenu(concertsPtr, totalConcerts, ticketsPtr, totalTickets); break;
        case 6: viewTicketMenu(concertsPtr, totalConcerts, ticketsPtr, totalTickets); break;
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

  // Clean up heap memory
  delete[] concertsPtr;
  concertsPtr = nullptr;

  for (int i = 0; i < totalTickets; i++) {
    delete ticketsPtr[i]; // Free each StandardTicket / VIPTicket obj
  }
  delete[] ticketsPtr; // Free the array of Ticket* pointers
  ticketsPtr = nullptr;
}

// This is a lot of lines lol