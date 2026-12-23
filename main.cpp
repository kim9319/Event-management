#include <iostream>
#include <string>
using namespace std;

// Classes hereeee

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

// Main
//Basically there is the terminal accept w and s to move up / down then make the arrow move 

//selection just the position of the arrow  right now 

int main() {

    string menu[] = {
        "Add concert",
        "View concert",
        "Search concert",
        "Update concert",
        "Cancel concert",
        "Book ticket",
        "View/Cancel ticket booking",
        "Exit"
    };

    const int total = 8;

    int selected = 0;
    char input;

    while (true) {

        // Clear terminal
        cout << "\033[2J\033[H";

        cout << "-----------------------------------\n";
        cout << "\tCONCERT TICKET MENU\n";
        cout << "-----------------------------------\n\n";

        // Loop throught all the menu item and display them
        for (int i = 0; i < total; i++) {
            //coool little arrow
            if (i == selected) {

                cout << "\033[32m"; // Green start here

                cout << "-> " << i + 1 << ". " << menu[i];

                cout << "\033[0m" << endl; // Reset color back to normal

            } else {

                cout << "  " << i + 1 << ". " << menu[i] << endl;

            }
        }

        cout << "\nW/S = Up/Down | E = Confirm | Q = Quit\n";
        cout << "Input: " << flush;

        if (!(cin >> input)) {
            break;
        }

        // Move up
        if (input == 'w' || input == 'W') {

            selected = (selected - 1 + total) % total;

        }

        // Move down
        else if (input == 's' || input == 'S') {

            selected = (selected + 1) % total;

        }

        // Confirm selection 
        else if (input == 'e' || input == 'E') {

            // Clear terminal
            cout << "\033[2J\033[H";

            switch (selected) {

                case 0:
                    addConcertMenu();
                    break;

                case 1:
                    viewConcertMenu();
                    break;

                case 2:
                    searchConcertMenu();
                    break;

                case 3:
                    updateConcertMenu();
                    break;

                case 4:
                    cancelConcertMenu();
                    break;

                case 5:
                    bookTicketMenu();
                    break;

                case 6:
                    viewTicketMenu();
                    break;

                case 7:
                    cout << "\n\nExiting program...\n";
                    return 0;
            }
            //return to menu
            cout << "\nPress Enter to return to menu...";

            cin.ignore(10000, '\n');
            cin.get();
        }

        // Quit press q 
        else if (input == 'q' || input == 'Q') {

            cout << "\nExiting program...\n";
            break;

        }
    }

    return 0;
}