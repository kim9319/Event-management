#include <iostream>

using namespace std;

class Concert {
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

class StandardTicket : public Ticket {

};

class VIPTicket : public Ticket {
  
};

void addConcertMenu() {
  cout << "Add concert";
}

void viewConcertMenu() {
  cout << "View concert";
}

void searchConcertMenu() {
  cout << "Search concert";
}

void updateConcertMenu() {
  cout << "Update concert";
}

void cancelConcertMenu() {
  cout << "Cancel concert";
}

void bookTicketMenu() {
  cout << "Book ticket";
}

void viewTicketMenu() {
  cout << "View ticket";
}

int main() {
  // Menu
  cout << "-----------------------------------\n";
  cout << "\tCONCERT TICKET MENU\t\n";
  cout << "-----------------------------------\n";
  cout << "1) Add concert\n";
  cout << "2) View concert\n";
  cout << "3) Search concert\n";
  cout << "4) Update concert\n";
  cout << "5) Cancel concert\n";
  cout << "6) Book ticket\n";
  cout << "7) View/Cancel ticket booking\n";
  cout << "0) Exit\n";

  int choice;
  do {
    cout << "Enter choice (1-7, 0 for exit): ";
    cin >> choice;
  } while (choice < 0 || choice > 7);

  switch (choice) {
    case 1: addConcertMenu(); break;
    case 2: viewConcertMenu(); break;
    case 3: searchConcertMenu(); break;
    case 4: updateConcertMenu(); break;
    case 5: cancelConcertMenu(); break;
    case 6: bookTicketMenu(); break;
    case 7: viewTicketMenu(); break;
    case 0: break;
  }
}