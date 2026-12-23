#include <iostream>
#include <string>

using namespace std;

class Concert {
  private:
    int id, capacity, ticketsSold;
    string title, artist, date;
    float basePrice;
};

class Ticket {
  protected:
    int ticketId, concertId;
    string buyerName;
    float basePrice;
};

class StandardTicket : public Ticket {};

class VIPTicket : public Ticket {};

// Function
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
  string menu[] = {
    "Add concert",
    "View concert",
    "Search concert",
    "Update concert",
    "Cancel concert",
    "Book ticket",
    "View/Cancel ticket booking",
    "Exit",
  };

  const int menuOptionsNum = sizeof(menu) / sizeof(menu[0]);
  int choice = 0;
  char input;

  while (true) {
    cout << "\033[2J\033[H"; // Clear terminal + moves cursor to top left (R1, C1)

    cout << "-----------------------------------\n";
    cout << "\tCONCERT TICKET MENU\n";
    cout << "-----------------------------------\n";

    for (int i = 0; i < menuOptionsNum; i++) {
      if (i == choice) {
        // Selected row
        cout << "\033[32m"; // Green color text
        cout << "-> " << i + 1 << ") " << menu[i];
        cout << "\033[0m" << '\n'; // Reset color back to normal
      } else {
        // Unselected row
        cout << "   " << i + 1 << ") " << menu[i] << '\n';
      }
    }

    cout << "\nW/S = Up/Down | E = Confirm | Q = Quit\n";
    cout << "Input: " << flush;

    if (!(cin >> input)) break;

    if (input == 'w' || input == 'W') { // "W" to move up
      choice = (choice - 1 + menuOptionsNum) % menuOptionsNum;

    } else if (input == 's' || input == 'S') { // "S" to move down
      choice = (choice + 1) % menuOptionsNum;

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
        case 7: cout << "\n\nExiting program...\n"; return 0;
      }

      // Return to menu
      cout << "\nPress Enter to return to menu...";
      cin.ignore(10000, '\n');
      cin.get();

    } else if (input == 'q' || input == 'Q') { // "Q" to quit
      cout << "\nExiting program...";
      break;
    }
  }
}