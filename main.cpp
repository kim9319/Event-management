#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;

void line();

// ANSI / 24-bit RGB
namespace tui {
  inline string rgb(int r, int g, int b) {
    return "\033[38;2;" + to_string(r) + ";" + to_string(g) + ";" + to_string(b) + "m";
  }
  inline const char* reset()   { return "\033[0m"; }
  inline const char* bold()    { return "\033[1m"; }
  inline const char* dim()     { return "\033[2m"; }
  inline const char* clear()   { return "\033[2J\033[H"; }
  inline const char* hideCur() { return "\033[?25l"; }
  inline const char* showCur() { return "\033[?25h"; }

  // Busy-wait delay
  inline void sleepMs(int ms) {
    volatile long spins = static_cast<long>(ms) * 250000LL;
    for (long i = 0; i < spins; ++i) {
    }
  }

  // Horizontal RGB lerp across a line
  string gradientLine(const string& line,
                      const int startRgb[3],
                      const int endRgb[3]) {
    string out;
    const size_t n = line.size();
    for (size_t i = 0; i < n; ++i) {
      float t = (n <= 1) ? 0.0f : static_cast<float>(i) / static_cast<float>(n - 1);
      int r = static_cast<int>(startRgb[0] + t * (endRgb[0] - startRgb[0]));
      int g = static_cast<int>(startRgb[1] + t * (endRgb[1] - startRgb[1]));
      int b = static_cast<int>(startRgb[2] + t * (endRgb[2] - startRgb[2]));
      out += rgb(r, g, b);
      out.push_back(line[i]);
    }
    out += reset();
    return out;
  }

  void showIntroScreen() {
    const string banner[5] = {
      "  ____  ___  _   _  ____ _____ ____ _____   _____ ___ ____ _  _______ _____   __  __    _    _   _    _    ____ _____ ____  ",
      " / ___|/ _ \\| \\ | |/ ___| ____|  _ \\_   _| |_   _|_ _/ ___| |/ / ____|_   _| |  \\/  |  / \\  | \\ | |  / \\  / ___| ____|  _ \\ ",
      "| |   | | | |  \\| | |   |  _| | |_) || |     | |  | | |   | ' /|  _|   | |   | |\\/| | / _ \\ |  \\| | / _ \\| |  _|  _| | |_) |",
      "| |___| |_| | |\\  | |___| |___|  _ < | |     | |  | | |___| . \\| |___  | |   | |  | |/ ___ \\| |\\  |/ ___ \\ |_| | |___|  _ < ",
      " \\____|\\___/|_| \\_|\\____|_____|_| \\_\\|_|     |_| |___\\____|_|\\_\\_____| |_|   |_|  |_/_/   \\_\\_| \\_/_/   \\_\\____|_____|_| \\_\\"
    };

    // Subtle animated gradient shift (blue -> purple -> rose)
    for (int frame = 0; frame < 14; ++frame) {
      float shift = 0.5f + 0.5f * sin(frame * 0.35f);
      const int left[3] = {72, 145, 255};
      const int right[3] = {
        static_cast<int>(185 + shift * 55),
        static_cast<int>(110 - shift * 20),
        static_cast<int>(190 - shift * 30)
      };

      cout << clear() << "\n";
      for (int r = 0; r < 5; ++r) {
        cout << bold() << gradientLine(banner[r], left, right) << "\n";
      }
      cout << "\n" << dim() << "  Initializing UI frame buffer..." << reset() << flush;
      sleepMs(90);
    }
  }

  void showBuffering(const string& label, int durationMs = 900) {
    const char spinner[] = {'|', '/', '-', '\\'};
    const int steps = 20;
    const int barWidth = 28;
    int frameDelay = durationMs / steps;
    if (frameDelay < 20) frameDelay = 20;

    const int gradStart[3] = {90, 170, 255};
    const int gradEnd[3]   = {225, 115, 160};

    cout << clear() << "\n\n";
    cout << rgb(120, 130, 165) << "  STATUS  " << reset() << label << "\n\n";

    for (int i = 0; i <= steps; ++i) {
      float pct = static_cast<float>(i) / static_cast<float>(steps);
      int filled = static_cast<int>(pct * barWidth);

      cout << "\r  " << rgb(110, 210, 165) << spinner[i % 4] << reset() << " [";
      for (int c = 0; c < barWidth; ++c) {
        if (c < filled) {
          cout << gradientLine("#", gradStart, gradEnd);
        } else {
          cout << rgb(70, 76, 98) << "-" << reset();
        }
      }
      cout << "] " << setw(3) << static_cast<int>(pct * 100) << "%" << flush;
      sleepMs(frameDelay);
    }
    cout << "\n";
    sleepMs(180);
  }

  void drawInputBox(const string& hint, const string& prompt) {
    const string border = "------------------------------------------------------------";
    cout << "\n" << rgb(95, 115, 165) << "  +" << border << "+\n";
    cout << "  | " << rgb(140, 150, 180) << hint;
    if (hint.size() < border.size() - 1) {
      cout << string(border.size() - 1 - hint.size(), ' ');
    }
    cout << rgb(95, 115, 165) << "|\n";
    cout << "  +" << border << "+\n" << reset();
    cout << "  " << rgb(120, 200, 255) << prompt << reset() << flush;
  }
} // namespace tui---------------------------------------------------------------------------------------------------------------

class Concert {
  private:
    int id, capacity, ticketsSold;
    string title, artist, date;
    float basePrice, VIPRate, revenue;

  public:
    // Default constructor with initialization list
    Concert() : id(0), title(""), artist(""), date(""), capacity(0), ticketsSold(0), basePrice(0.0), VIPRate(1.5), revenue(0.0) {
    }

    // Parameterized constructor with initialization list
    Concert(int id, string title, string artist, string date, int capacity, int ticketsSold, float basePrice, float VIPRate, float revenue = 0.0)
        : id(id), title(title), artist(artist), date(date), capacity(capacity), ticketsSold(ticketsSold), basePrice(basePrice), VIPRate(VIPRate),
          revenue(revenue) {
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
      this->revenue = other.revenue;
    }

    // Destructor
    ~Concert() {
    }

    // Friend functions
    friend void printConcertRow(Concert &, bool, bool, bool, bool);
    friend void displayConcertDetails(Concert &);

    // Friend classes
    friend class Ticket;

    // Overloaded operator
    Concert &operator+=(const Concert &other) {
      this->capacity += other.capacity;
      this->ticketsSold += other.ticketsSold;
      this->revenue += other.revenue;
      return *this;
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
    float getRevenue() {
      return revenue;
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
    void setRevenue(float revenue) {
      this->revenue = revenue;
    }
};

class Ticket {
  protected:
    int ticketId{}, concertId{};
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
      cout << left << setw(11) << "Ticket ID" << ": " << ticketId << '\n'
           << left << setw(11) << "Concert" << ": " << title << '\n'
           << left << setw(11) << "Artist" << ": " << artist << '\n'
           << left << setw(11) << "Date" << ": " << date << '\n'
           << left << setw(11) << "Buyer Name" << ": " << buyerName << '\n'
           << left << setw(11) << "Tier" << ": " << getTier() << '\n'
           << left << setw(11) << "Total Price" << ": RM" << fixed << setprecision(2) << getFinalPrice() << '\n';
      line();
    }

    // Overloaded function
    void displayTicket(Concert &c) {
      string buyerNameStr = (buyerName.length() > 20) ? buyerName.substr(0, 17) + "..." : buyerName;
      string concertNameStr = (c.title.length() > 22) ? c.title.substr(0, 19) + "..." : c.title;

      cout << left << setw(4) << (to_string(ticketId) + ")") << setw(21) << buyerNameStr << setw(23) << concertNameStr << setw(9) << getTier() << "RM"
           << fixed << setprecision(2) << getFinalPrice() << '\n';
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
      cout << left << setw(11) << "VIP Rate" << ": " << fixed << setprecision(2) << VIPRate << "x\n"
           << left << setw(11) << "Perks" << ": Front-row access & backstage pass\n";
      line();
    }
};

// Formatting
void line() {
  cout << "======================================================================\n";
}

const int GradConcertstart[3] = {90, 170, 255};
const int GradConcertEnd[3]   = {225, 115, 160};
void centerText(const string& text,
                const int startRgb[3],
                const int endRgb[3],
                int dashCount = 70) {
  int textLength = text.length();
  int padding = (dashCount > textLength) ? (dashCount - textLength) / 2 : 0;

  for (int i = 0; i < padding; i++) {
    cout << " ";
  }
  cout << tui::gradientLine(text, startRgb, endRgb);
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

void printConcertRow(Concert &c, bool showArtist = false, bool showDate = false, bool showSeatsLeft = false, bool showRevenue = false) {
  int seatsLeft = c.capacity - c.ticketsSold;

  string idStr = to_string(c.id) + ")";
  string titleStr = (c.title.length() > 29) ? c.title.substr(0, 26) + "..." : c.title;
  string artistStr = (c.artist.length() > 20) ? c.artist.substr(0, 17) + "..." : c.artist;
  string dateStr = "(" + c.date + ")";

  cout << left << setw(4) << idStr << setw(30) << titleStr;
  if (showArtist) cout << setw(21) << artistStr;
  if (showDate) cout << setw(14) << dateStr;
  if (showSeatsLeft) {
    if (seatsLeft == 0) {
      cout << "\033[9m" << setw(22) << "      [SOLD OUT]" << "\033[0m";
    } else {
      cout << setw(22) << "[" + to_string(seatsLeft) + "/" + to_string(c.capacity) + " seats left]";
    }
  }
  if (showRevenue) cout << "Revenue: RM" << fixed << setprecision(2) << c.revenue;
  cout << '\n';
}

void displayConcertDetails(Concert &c) {
  int seatsLeft = c.capacity - c.ticketsSold;
  float VIPPrice = c.basePrice * c.VIPRate;

  stringstream VIPLabel;
  VIPLabel << "VIP ticket (" << fixed << setprecision(2) << c.VIPRate << "x)";

  line();
  centerText(c.title,GradConcertstart,GradConcertEnd);
  line();
  cout << left << setw(18) << "Artist" << ": " << c.artist << '\n';
  cout << left << setw(18) << "Date" << ": " << c.date << '\n';
  cout << left << setw(18) << "Seats Left" << ": " << seatsLeft << " / " << c.capacity << '\n';
  cout << left << setw(18) << "Standard ticket" << ": RM" << fixed << setprecision(2) << c.basePrice << '\n';
  cout << left << setw(18) << VIPLabel.str() << ": RM" << fixed << setprecision(2) << VIPPrice << '\n';
}

int findConcertIndexById(Concert* concertsPtr, int totalConcerts, int targetId) {
  for (int i = 0; i < totalConcerts; i++) {
    if (concertsPtr[i].getId() == targetId) {
      return i;
    }
  }

  return -1;
}

int findTicketIndexById(Ticket** ticketsPtr, int totalTickets, int targetId) {
  for (int i = 0; i < totalTickets; i++) {
    if ((*ticketsPtr[i]).getTicketId() == targetId) {
      return i;
    }
  }

  return -1;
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
  if (!ticketsFile.is_open()) return nullptr;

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
  centerText("Add Concert Menu",GradConcertstart,GradConcertEnd);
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
  float VIPRate = getValidatedFloat("Enter VIP tickets rate multiplier (e.g. 1.5): ", 1.0);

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
  pressEnterToReturn();
}

void viewConcertMenu(Concert* concertsPtr, int totalConcerts) {
  line();
  centerText("View Concert Menu",GradConcertstart,GradConcertEnd);
  line();

  if (totalConcerts == 0) {
    cout << "No concerts available.\n";
    pressEnterToReturn();
    return;
  }

  Concert summary;
  for (int i = 0; i < totalConcerts; i++) {
    printConcertRow(concertsPtr[i], true, true, true, true);
    summary += concertsPtr[i]; // summary.operator+=(concertsPtr[i])
  }
  line();
  cout << "Total Seats Sold: " << summary.getTicketsSold() << " / " << summary.getCapacity() << '\n';
  cout << "Total Revenue: RM" << fixed << setprecision(2) << summary.getRevenue() << '\n';
  cout << "\n0) Back to Main Menu\n";

  int idx = -1;
  while (true) {
    int choice = getValidatedInt("Select a concert to display (0 to go back): ", 0);
    if (choice == 0) return;

    idx = findConcertIndexById(concertsPtr, totalConcerts, choice);
    if (idx != -1) break;
    cout << "Concert ID [" << choice << "] not found. Please try again.\n";
  }

  clearScreen();
  displayConcertDetails(concertsPtr[idx]);
  pressEnterToReturn();
}

void searchConcertMenu(Concert* concertsPtr, int totalConcerts) {
  line();
  centerText("Search Concert Menu",GradConcertstart,GradConcertEnd);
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

  if (choice == 1) {
    // Search by concert ID
    int concertId = getValidatedInt("Enter concert ID: ", 1);

    clearScreen();
    line();
    centerText("Result for ID: " + to_string(concertId),GradConcertstart,GradConcertEnd);
    line();
    for (int i = 0; i < totalConcerts; i++) {
      if (concertsPtr[i].getId() == concertId) {
        displayConcertDetails(concertsPtr[i]);
        pressEnterToReturn();
        return;
      }
    }

    cout << "\nNo matching concert found.\n";
    pressEnterToReturn();
    return;
  }

  // For choices 2, 3, 4
  int* foundIndices = new int[totalConcerts];
  int totalFoundConcerts = 0;

  if (choice == 2) {
    // Search by concert name
    string keyword = toLowerStr(getValidatedString("Enter concert name: "));

    clearScreen();
    line();
    centerText("Result for concert name: \"" + keyword + "\"",GradConcertstart,GradConcertEnd);
    line();
    for (int i = 0; i < totalConcerts; i++) {
      if (toLowerStr(concertsPtr[i].getTitle()).find(keyword) != string::npos) {
        foundIndices[totalFoundConcerts] = i;
        totalFoundConcerts++;
        printConcertRow(concertsPtr[i], true, true);
      }
    }

  } else if (choice == 3) {
    // Search by artist name
    string keyword = toLowerStr(getValidatedString("Enter artist name: "));

    clearScreen();
    line();
    centerText("Result for artist name: \"" + keyword + "\"",GradConcertstart,GradConcertEnd);
    line();
    for (int i = 0; i < totalConcerts; i++) {
      if (toLowerStr(concertsPtr[i].getArtist()).find(keyword) != string::npos) {
        foundIndices[totalFoundConcerts] = i;
        totalFoundConcerts++;
        printConcertRow(concertsPtr[i], true, true);
      }
    }

  } else if (choice == 4) {
    // Search by concert date
    string targetDate = getValidatedDate("Enter concert date: ");

    clearScreen();
    line();
    centerText("Result for concert date: [" + targetDate + "]",GradConcertstart,GradConcertEnd);
    line();
    for (int i = 0; i < totalConcerts; i++) {
      if (concertsPtr[i].getDate() == targetDate) {
        foundIndices[totalFoundConcerts] = i;
        totalFoundConcerts++;
        printConcertRow(concertsPtr[i], true, true);
      }
    }
  }

  if (totalFoundConcerts == 0) {
    cout << "No matching concerts found.\n";
    delete[] foundIndices;
    pressEnterToReturn();
    return;
  }

  cout << "0) Back to Main Menu\n";

  while (true) {
    int selection = getValidatedInt("Enter the concert ID to display futher details: ", 0);

    if (selection == 0) {
      delete[] foundIndices;
      return;
    }

    int matchedRealIdx = -1;
    for (int i = 0; i < totalFoundConcerts; i++) {
      int idx = foundIndices[i];
      if (concertsPtr[idx].getId() == selection) {
        matchedRealIdx = idx;
        break;
      }
    }

    if (matchedRealIdx != -1) {
      clearScreen();
      displayConcertDetails(concertsPtr[matchedRealIdx]);
      delete[] foundIndices;
      pressEnterToReturn();
      return;

    } else {
      cout << "Concert ID [" << selection << "] is not in the search results. Please try again.\n";
    }
  }
}

void updateConcertMenu(Concert* concertsPtr, int totalConcerts) {
  line();
  centerText("Update Concert Menu",GradConcertstart,GradConcertEnd);
  line();

  if (totalConcerts == 0) {
    cout << "No concerts available.\n";
    pressEnterToReturn();
    return;
  }

  for (int i = 0; i < totalConcerts; i++) {
    printConcertRow(concertsPtr[i], true);
  }

  int idx = -1;
  while (true) {
    int choice = getValidatedInt("\nSelect a concert to update (0 to cancel): ", 0);
    if (choice == 0) return;

    idx = findConcertIndexById(concertsPtr, totalConcerts, choice);
    if (idx != -1) break;
    cout << "Concert ID [" << choice << "] not found. Please try again.\n";
  }

  Concert tempConcert(concertsPtr[idx]); // Calls copy constructor

  while (true) {
    clearScreen();
    displayConcertDetails(tempConcert);
    cout << "\n1) Title\n2) Artist\n3) Date\n4) Capacity\n5) Base Price\n6) VIP Rate\n7) Save & Return\n0) Discard Changes & Return\n";
    int field = getValidatedInt("Select field to update: ", 0, 7);

    if (field == 0) {
      cout << "\nChanges discarded.\n";
      pressEnterToReturn();
      return;
    }

    if (field == 7) {
      concertsPtr[idx] = tempConcert;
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

void cancelConcertMenu(Concert*&concertsPtr, int &totalConcerts, Ticket**&ticketsPtr, int &totalTickets) {
  line();
  centerText("Cancel Concert Menu",GradConcertstart,GradConcertEnd);
  line();

  if (totalConcerts == 0) {
    cout << "No concerts available.\n";
    pressEnterToReturn();
    return;
  }

  for (int i = 0; i < totalConcerts; i++) {
    printConcertRow(concertsPtr[i], true);
  }
  cout << "0) Back to Main Menu\n";

  int idx = -1;
  while (true) {
    int choice = getValidatedInt("Select a concert ID to cancel (0 to go back): ", 0);
    if (choice == 0) return;

    idx = findConcertIndexById(concertsPtr, totalConcerts, choice);
    if (idx != -1) break;
    cout << "Concert ID [" << choice << "] not found. Please try again.\n";
  }

  int cancelledConertId = concertsPtr[idx].getId();
  clearScreen();
  displayConcertDetails(concertsPtr[idx]);

  // Warn the users and issue refunds
  int affectedTicketsSold = concertsPtr[idx].getTicketsSold();
  float totalRefund = concertsPtr[idx].getRevenue();
  if (affectedTicketsSold > 0) {
    cout << "\nWarning: " << affectedTicketsSold << " ticket(s) are booked for this concert.\n"
         << "Cancelling will automatically cancel those tickets and refund RM" << fixed << setprecision(2) << totalRefund << ".\n";
  }

  // Confirmation
  char confirm = getValidatedChar("Are you sure you want to cancel this concert? (Y/N): ", "YN");

  if (confirm == 'N') {
    cout << "Cancellation aborted.\n";
    pressEnterToReturn();
    return;

  } else if (confirm == 'Y') {
    // ticketsPtr delete/replace
    if (affectedTicketsSold > 0 && totalTickets > 0) {
      int remainingTickets = 0;
      for (int i = 0; i < totalTickets; i++) {
        if (ticketsPtr[i]->getConcertId() != cancelledConertId) {
          remainingTickets++;
        }
      }

      if (remainingTickets == 0) {
        // Ticket 1 -> 0
        for (int i = 0; i < totalTickets; i++) {
          delete ticketsPtr[i];
        }
        delete[] ticketsPtr;
        ticketsPtr = nullptr;
        totalTickets = 0;

      } else {
        // Ticket normal amt -> -1
        Ticket** newTicketsPtr = new Ticket*[remainingTickets];
        int newTicketIdx = 0;

        for (int i = 0; i < totalTickets; i++) {
          if (ticketsPtr[i]->getConcertId() == cancelledConertId) {
            delete ticketsPtr[i];
          } else {
            newTicketsPtr[newTicketIdx] = ticketsPtr[i];
            newTicketIdx++;
          }
        }

        delete[] ticketsPtr;
        ticketsPtr = newTicketsPtr;
        totalTickets = remainingTickets;
      }

      saveAllTickets(ticketsPtr, totalTickets);
    }

    // concertsPtr delete/replace
    if (totalConcerts == 1) {
      // Concert 1 -> 0
      delete[] concertsPtr;
      concertsPtr = nullptr;
      totalConcerts = 0;

    } else {
      // Concert normal amt -> -1
      Concert* newConcertsPtr = new Concert[totalConcerts - 1];
      int newConcertIdx = 0;
      for (int i = 0; i < totalConcerts; i++) {
        if (i != idx) {
          newConcertsPtr[newConcertIdx] = concertsPtr[i];
          newConcertIdx++;
        }
      }

      delete[] concertsPtr;
      concertsPtr = newConcertsPtr;
      totalConcerts--;
    }

    saveAllConcerts(concertsPtr, totalConcerts);

    cout << "\nConcert cancelled successfully!\n";
    cout << affectedTicketsSold << " ticket(s) cancelled. Total refunded: RM" << fixed << setprecision(2) << totalRefund << '\n';

    pressEnterToReturn();
  }
}

void bookTicketMenu(Concert* concertsPtr, int totalConcerts, Ticket**&ticketsPtr, int &totalTickets) {
  line();
  centerText("Book Ticket Menu",GradConcertstart,GradConcertEnd);
  line();

  if (totalConcerts == 0) {
    cout << "No concerts available for booking.\n";
    pressEnterToReturn();
    return;
  }

  // Display available concerts
  for (int i = 0; i < totalConcerts; i++) {
    printConcertRow(concertsPtr[i], true, true, true);
  }
  cout << "0) Back to Main Menu\n";

  int idx = -1;
  while (true) {
    int choice = getValidatedInt("Select a concert to book (0 to go back): ", 0);
    if (choice == 0) return;

    idx = findConcertIndexById(concertsPtr, totalConcerts, choice);
    if (idx == -1) {
      cout << "Concert ID [" << choice << "] not found. Please try again.\n";
      continue;
    }

    int seatsLeft = concertsPtr[idx].getCapacity() - concertsPtr[idx].getTicketsSold();
    if (seatsLeft <= 0) {
      cout << "That concert is sold out. Please choose another concert or 0 to go back.\n";
    } else {
      break;
    }
  }

  // Booking input
  clearScreen();
  displayConcertDetails(concertsPtr[idx]);
  string buyerName = getValidatedString("\nEnter buyer name: ");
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
  concertsPtr[idx].setRevenue(concertsPtr[idx].getRevenue() + newTicket->getFinalPrice());
  saveAllConcerts(concertsPtr, totalConcerts);
  appendTicket(newTicket);

  // Result
  clearScreen();
  cout << "\nTicket booked successfully!\n";
  newTicket->displayTicket(concertsPtr, totalConcerts);
  pressEnterToReturn();
}

void viewTicketMenu(Concert* concertsPtr, int totalConcerts, Ticket**&ticketsPtr, int &totalTickets) {
  while (true) {
    clearScreen();
    line();
    centerText("View Ticket Menu",GradConcertstart,GradConcertEnd);
    line();

    if (totalTickets == 0) {
      cout << "No booked tickets found.\n";
      pressEnterToReturn();
      return;
    }

    // Display all tickets bought
    cout << left << setw(4) << "ID" << setw(21) << "Buyer" << setw(23) << "Concert" << setw(9) << "Tier"
         << "Price\n";
    line();
    for (int i = 0; i < totalTickets; i++) {
      int cIdx = findConcertIndexById(concertsPtr, totalConcerts, ticketsPtr[i]->getConcertId());
      ticketsPtr[i]->displayTicket(concertsPtr[cIdx]); // using the Concert &c overloaded function
    }

    Concert summary;
    for (int i = 0; i < totalConcerts; i++) {
      summary += concertsPtr[i]; // summary.operator+=(concertsPtr[i])
    }
    line();
    cout << "Total booked tickets: " << totalTickets << "\nTotal ticket revenue: RM" << fixed << setprecision(2) << summary.getRevenue() << '\n';

    cout << "\n1) View full ticket receipt\n";
    cout << "2) Cancel a ticket booking\n";
    cout << "0) Back to Main Menu\n";

    int choice = getValidatedInt("Enter your choice (0 to go back): ", 0, 2);
    if (choice == 0) return;

    // Match the ticket id with the search id and return foundIdx
    int foundIdx = -1;
    while (true) {
      int searchId = getValidatedInt("Enter Ticket ID (0 to cancel): ", 0);
      if (searchId == 0) break;

      foundIdx = findTicketIndexById(ticketsPtr, totalTickets, searchId);
      if (foundIdx != -1) break;
      cout << "Ticket ID [" << searchId << "] not found. Please try again.\n";
    }

    if (foundIdx == -1) continue;

    if (choice == 1) {
      // View full ticket receipt
      clearScreen();
      ticketsPtr[foundIdx]->displayTicket(concertsPtr, totalConcerts);
      pressEnterToReturn();

    } else if (choice == 2) {
      // Cancel a ticket booking
      clearScreen();
      ticketsPtr[foundIdx]->displayTicket(concertsPtr, totalConcerts);

      char confirm = getValidatedChar("Are you sure you want to cancel this ticket? (Y/N): ", "YN");
      if (confirm == 'N') {
        cout << "\nCancellation aborted.\n";
        pressEnterToReturn();
        continue;

      } else if (confirm == 'Y') {
        int cancelledConcertId = ticketsPtr[foundIdx]->getConcertId();
        for (int i = 0; i < totalConcerts; i++) {
          if (concertsPtr[i].getId() == cancelledConcertId) {
            int ticketsSold = concertsPtr[i].getTicketsSold();
            if (ticketsSold > 0) {
              concertsPtr[i].setTicketsSold(ticketsSold - 1);
              concertsPtr[i].setRevenue(concertsPtr[i].getRevenue() - ticketsPtr[foundIdx]->getFinalPrice());
            }
            break;
          }
        }

        delete ticketsPtr[foundIdx];

        if (totalTickets == 1) {
          // 1 -> 0
          delete[] ticketsPtr;
          ticketsPtr = nullptr;
          totalTickets = 0;

        } else {
          // normal -> -1
          Ticket** newPtr = new Ticket*[totalTickets - 1];
          int newIdx = 0;
          for (int i = 0; i < totalTickets; i++) {
            if (i != foundIdx) {
              newPtr[newIdx] = ticketsPtr[i];
              newIdx++;
            }
          }

          delete[] ticketsPtr;
          ticketsPtr = newPtr;
          totalTickets--;
        }

        saveAllTickets(ticketsPtr, totalTickets);
        saveAllConcerts(concertsPtr, totalConcerts);

        cout << "\nTicket cancelled successfully!\n";
        pressEnterToReturn();
      }
    }
  }
}

int main() {
  // Load data
  int totalConcerts = getTotalConcerts();
  Concert* concertsPtr = loadConcertsData(totalConcerts);

  int totalTickets = getTotalTickets();
  Ticket** ticketsPtr = loadTicketsData(totalTickets, concertsPtr, totalConcerts);

  // Set revenue
  for (int i = 0; i < totalTickets; i++) {
    for (int j = 0; j < totalConcerts; j++) {
      if (concertsPtr[j].getId() == ticketsPtr[i]->getConcertId()) {
        concertsPtr[j].setRevenue(concertsPtr[j].getRevenue() + ticketsPtr[i]->getFinalPrice());
        break;
      }
    }
  }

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

  const int menuGradStart[3] = {90, 170, 255};
  const int menuGradEnd[3]   = {225, 115, 160};

  const int menuOptsNum = sizeof(menuOpts) / sizeof(menuOpts[0]);
  int choice = 0;
  bool isRunning = true;
  string errMsg = "";

  cout << tui::hideCur();
  tui::showBuffering("Loading concert & ticket modules...", 850);
  cout << tui::showCur() << tui::clear() << "\n";

  while (isRunning) {
    cout<<"\n\n";
    const string banner[5] = {
      "  ____  ___  _   _  ____ _____ ____ _____   _____ ___ ____ _  _______ _____   __  __    _    _   _    _    ____ _____ ____  ",
      " / ___|/ _ \\| \\ | |/ ___| ____|  _ \\_   _| |_   _|_ _/ ___| |/ / ____|_   _| |  \\/  |  / \\  | \\ | |  / \\  / ___| ____|  _ \\ ",
      "| |   | | | |  \\| | |   |  _| | |_) || |     | |  | | |   | ' /|  _|   | |   | |\\/| | / _ \\ |  \\| | / _ \\| |  _|  _| | |_) |",
      "| |___| |_| | |\\  | |___| |___|  _ < | |     | |  | | |___| . \\| |___  | |   | |  | |/ ___ \\| |\\  |/ ___ \\ |_| | |___|  _ < ",
      " \\____|\\___/|_| \\_|\\____|_____|_| \\_\\|_|     |_| |___\\____|_|\\_\\_____| |_|   |_|  |_/_/   \\_\\_| \\_/_/   \\_\\____|_____|_| \\_\\"
    };
    
    for (int r = 0; r < 5; ++r) {
      cout << tui::gradientLine(banner[r], menuGradStart, menuGradEnd) << "\n";
    }
    line();

    if (!errMsg.empty()) {
      cout << errMsg << '\n';
      errMsg.clear();
    }

    // Print menu options
    for (int i = 0; i < menuOptsNum; i++) {
      if (i == choice) {
        // Selected row
        cout << tui::bold() << tui::rgb(110, 225, 165);// green color selected text
        cout << "-> " << i + 1 << ") " << menuOpts[i];
        cout << "\033[0m" << '\n'; // Reset color back to normal
      } 
      else {
        // Unselected row
        cout << tui::rgb(185, 192, 210)
               << "    " << (i + 1) << ") " << menuOpts[i] << tui::reset() << "\n";
      }
    }

    cout << "\nW/S = Up/Down | E = Confirm | Q = Quit\n";
    cout << "Input: ";
    string input;
    getline(cin, input);

    bool handled = false;
    for (char ch : input) {
      if (ch == 'w' || ch == 'W') { // "W" to move up
        choice = (choice - 1 + menuOptsNum) % menuOptsNum;
        handled = true;

      } else if (ch == 's' || ch == 'S') { // "S" to move down
        choice = (choice + 1) % menuOptsNum;
        handled = true;

      } else if (ch == 'e' || ch == 'E') { // "E" confirm selection
        clearScreen();
        switch (choice) {
          case 0: addConcertMenu(concertsPtr, totalConcerts); break;
          case 1: viewConcertMenu(concertsPtr, totalConcerts); break;
          case 2: searchConcertMenu(concertsPtr, totalConcerts); break;
          case 3: updateConcertMenu(concertsPtr, totalConcerts); break;
          case 4: cancelConcertMenu(concertsPtr, totalConcerts, ticketsPtr, totalTickets); break;
          case 5: bookTicketMenu(concertsPtr, totalConcerts, ticketsPtr, totalTickets); break;
          case 6: viewTicketMenu(concertsPtr, totalConcerts, ticketsPtr, totalTickets); break;
          case 7: isRunning = false; break; // Quit
        }
        handled = true;
        break;

      } else if (ch == 'q' || ch == 'Q') { // "Q" to quit
        isRunning = false;
        handled = true;
        break;
      }
    }

    clearScreen();
    if (!handled && !input.empty()) {
      errMsg = "Invalid input. Please try again.\n";
    }
  }

  // Exiting program
  clearScreen();
  cout << tui::showCur();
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