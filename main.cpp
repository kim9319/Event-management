#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>

using namespace std;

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
    volatile long long spins = static_cast<long long>(ms) * 250000LL;
    for (long long i = 0; i < spins; ++i) {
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
      "  ____  ___  _   _  ____ _____ ____ _____ ",
      " / ___|/ _ \\| \\ | |/ ___| ____|  _ \\_   _|",
      "| |   | | | |  \\| | |   |  _| | |_) || |  ",
      "| |___| |_| | |\\  | |___| |___|  _ < | |  ",
      " \\____|\\___/|_| \\_|\\____|_____|_| \\_\\|_|  "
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
      cout << rgb(130, 140, 175) << "  Concert & Ticket CLI  " << reset();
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
} // namespace tui

class Concert {
  private:
    int id, capacity, ticketsSold;
    string title, artist, date;
    float basePrice;
};

class Ticket {
  protected:
    int ticketId{}, concertId{};
    string buyerName;
    float basePrice{};
  public:
      virtual ~Ticket() = default;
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
  if (!(cin >> ticket)) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "  Invalid input.\n";
      return;
    }
    cin.ignore(10000, '\n'); // Consume trailing '\n' so cin.get() won't skip
    cout << "  Selected ticket #" << ticket << " staged.\n";
}

void viewTicketMenu() {
  cout << "\nView/Cancel ticket booking\n";
}

int main() {
  const string menu[] = {
    "Add concert",
    "View concert",
    "Search concert",
    "Update concert",
    "Cancel concert",
    "Book ticket",
    "View/Cancel ticket booking",
    "Exit",
  };
  const int menuCount = sizeof(menu) / sizeof(menu[0]);

  const int menuGradStart[3] = {90, 170, 255};
  const int menuGradEnd[3]   = {225, 115, 160};

  int choice = 0;
  char input;

  //tui
  cout << tui::hideCur();
  tui::showIntroScreen();
  tui::showBuffering("Loading concert & ticket modules...", 850);

  while (true) {
      cout << tui::clear() << "\n";
      cout << tui::bold()
           << tui::gradientLine("  CONCERT TICKET MANAGER", menuGradStart, menuGradEnd)
           << "\n";
      cout << tui::dim() << "  OOP Classes: Concert | Ticket | StandardTicket | VIPTicket\n\n" << tui::reset();

      for (int i = 0; i < menuCount; ++i) {
        if (i == choice) {
          cout << tui::bold() << tui::rgb(110, 225, 165)
               << "  > " << (i + 1) << ") " << menu[i] << tui::reset() << "\n";
        } else {
          cout << tui::rgb(185, 192, 210)
               << "    " << (i + 1) << ") " << menu[i] << tui::reset() << "\n";
        }
      }

      tui::drawInputBox("W/S = Up/Down  |  E = Confirm  |  Q = Quit", "> ");

    if (!(cin >> input)) break;

    if (input == 'w' || input == 'W') {
          choice = (choice - 1 + menuCount) % menuCount;
        } else if (input == 's' || input == 'S') {
          choice = (choice + 1) % menuCount;
        } else if (input == 'e' || input == 'E') {
          cout << tui::clear();
          switch (choice) {
            case 0: addConcertMenu(); break;
            case 1: viewConcertMenu(); break;
            case 2: searchConcertMenu(); break;
            case 3: updateConcertMenu(); break;
            case 4: cancelConcertMenu(); break;
            case 5: bookTicketMenu(); break;
            case 6: viewTicketMenu(); break;
            case 7:
              tui::showBuffering("Saving session & exiting...", 500);
              cout << tui::showCur();
              return 0;
          }
          tui::showBuffering("Syncing view...", 350);
          cout << "\n  Press Enter to return to menu..." << flush;
          cin.ignore(10000, '\n');
          cin.get();
        } else if (input == 'q' || input == 'Q') {
          tui::showBuffering("Closing terminal UI...", 400);
          break;
        }
      }

      cout << tui::showCur() << "\n";
      return 0;
    }
