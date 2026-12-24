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

#include <fstream>  // ifstream, ofstream
#include <iostream> // cout, cin
#include <sstream>
#include <string> // string

using namespace std;

class Concert {
  private:
    int id, capacity, ticketsSold;
    string title, artist, date;
    float basePrice;

  public:
    // Default constructor with initialization list
    Concert() : id(0), title(""), artist(""), date(""), capacity(0), ticketsSold(0), basePrice(0) {
    }

    // Parameterized constructor
    Concert(
      int id, string title, string artist, string date, int capacity, int ticketsSold,
      float basePrice
    ) {
      this->id = id;
      this->title = title;
      this->artist = artist;
      this->date = date;
      this->capacity = capacity;
      this->ticketsSold = ticketsSold;
      this->basePrice = basePrice;
    }
};

class Ticket {
  protected:
    int ticketId, concertId;
    string buyerName;
    float basePrice;
};

class StandardTicket : public Ticket {};

class VIPTicket : public Ticket {};

Concert* loadConcertsData() {
  int totalLines = 0;
  string line = "";

  ifstream concertsFile("concerts.csv");
  if (!concertsFile.is_open()) {
    totalLines = 0;
    return nullptr;
  }

  while (getline(concertsFile, line)) {
    if (!line.empty()) {
      totalLines++;
    }
  }

  if (totalLines == 0) return;

  Concert* ptr = new Concert[totalLines];
  for (int i = 0; i < totalLines; i++) {
    getline(concertsFile, line);

    stringstream ss(line);
    string idStr, titleStr, artistStr, dateStr, capacityStr, ticketsSoldStr, basePriceStr;

    getline(ss, idStr, ',');
    getline(ss, titleStr, ',');
    getline(ss, artistStr, ',');
    getline(ss, dateStr, ',');
    getline(ss, capacityStr, ',');
    getline(ss, ticketsSoldStr, ',');
    getline(ss, basePriceStr, ',');

    ptr[i] = Concert(
      stoi(idStr),
      titleStr,
      artistStr,
      dateStr,
      stoi(capacityStr),
      stoi(ticketsSoldStr),
      stof(basePriceStr)
    );
  }

  return ptr;
}

void saveConcerts() {
}

// Menu functions
void addConcertMenu() {
  cout << "\nAdd concert\n";
}

void viewConcertMenu() {
  cout << "\nView concert\n";
}

void searchConcertMenu() {
  cout << "\nSearch concert\n";
}

void updateConcertMenu() {
  cout << "\nUpdate concert\n";
}

void cancelConcertMenu() {
  cout << "\nCancel concert\n";
}

void bookTicketMenu() {
  cout << "\nBook ticket\n";
  int ticket;
  cout << "\nEnter your selected ticket: ";
  cin >> ticket;
}

void viewTicketMenu() {
  cout << "\nView/Cancel ticket booking\n";
}

int main() {
  Concert* concertsPtr = loadConcertsData();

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

  while (true) {
    cout << "\033[2J\033[H"; // Clear terminal + moves cursor to top left (R1, C1)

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
    cout << "Input: " << flush;

    if (!(cin >> input)) break;

    if (input == 'w' || input == 'W') { // "W" to move up
      choice = (choice - 1 + menuOptsNum) % menuOptsNum;

    } else if (input == 's' || input == 'S') { // "S" to move down
      choice = (choice + 1) % menuOptsNum;

    } else if (input == 'e' || input == 'E') { // "E" confirm selection
      // Clear terminal
      cout << "\033[2J\033[H";

      switch (choice) {
        case 0: addConcertMenu(); break;
        case 1: viewConcertMenu(); break;
        case 2: searchConcertMenu(); break;
        case 3: updateConcertMenu(); break;
        case 4: cancelConcertMenu(); break;
        case 5: bookTicketMenu(); break;
        case 6: viewTicketMenu(); break;
        case 7: {
          cout << "\n\nExiting program...\n";
          delete[] concertsPtr;
          concertsPtr = nullptr;
          return 0;
        }
      }

      // Return to menu
      cout << "\nPress Enter to return to menu...";
      cin.ignore(10000, '\n');
      cin.get();

    } else if (input == 'q' || input == 'Q') { // "Q" to quit
      cout << "\nExiting program...";
      delete[] concertsPtr;
      concertsPtr = nullptr;
      break;
    }
  }
}