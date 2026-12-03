/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                                ABSTRACTION                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is Abstraction?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Abstraction = SHOW only the essential, useful features to the user,
 *    and HIDE all the complex inside details the user doesn't need
 *  ✔ Simple words: the user knows WHAT something does — not HOW it does
 *    it inside
 *
 *  ✔ Real life: when you drive a CAR you only need to know — turn the
 *    steering, press the accelerator, press the brake. Engine ke andar
 *    fuel injection, combustion, pistons kaise kaam karte hain — yeh
 *    jaanne ki zaroorat nahi. That complexity is hidden behind the car's
 *    "interface" (steering, pedals).
 *
 *              USER sees                  HIDDEN inside
 *          ┌──────────────────┐       ┌──────────────────────────┐
 *          │  startCar()      │ ────► │ engageIgnition()         │
 *          │  brake()         │       │ igniteFuel()             │
 *          │                  │       │ checkBattery() ...       │
 *          └──────────────────┘       └──────────────────────────┘
 *               WHAT                            HOW
 *
 *  How do we get abstraction in C++?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ 1. Classes      → make only the needed members public (interface),
 *                      keep the implementation private
 *  ✔ 2. Abstract classes / interfaces → pure virtual functions say
 *                      "WHAT to do", child classes give the "HOW"
 *                      (full detail: 11_AbstractClass.cpp)
 *  ✔ 3. Header files → users see only the .h (declarations), not the
 *                      .cpp (bodies)
 *
 *  Why abstraction matters
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Less complexity for the user — only the needed things are visible
 *  ✔ Inside code can change easily without touching the user-facing part
 *    (change igniteFuel()'s logic → people calling startCar() see no
 *    difference)
 *  ✔ Code stays clean and maintainable because WHAT and HOW are separate
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL TOPICS IN THIS FILE                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   Abstraction via a class        ─► public startCar(), private steps
 *   Hiding implementation details  ─► TV, Car — use without the circuit
 *   Showing only essential features ─► Smartphone
 *   Abstraction via an interface   ─► MusicPlayer knows only play()
 *   Abstraction via header files   ─► .h shows WHAT, .cpp hides HOW
 *   Abstraction vs Encapsulation   ─► table + example
 *
 *  ✔ Read first: 10_VirtualFunction.cpp → 11_AbstractClass.cpp
 *  ✔ This file = the IDEA of abstraction; file 11 = the C++ TOOL
 *    (abstract class, pure virtual, interface) in full detail
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Abstraction via a class
│  ✔ The user only knows startCar() — call it and the car starts
│  ✔ igniteFuel() and engageIgnition() are PRIVATE: the user can't call
│    them and doesn't even need to know they exist
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Car {
private:
    void engageIgnition() { cout << "Ignition engaged..." << endl; }
    void igniteFuel() { cout << "Fuel ignited..." << endl; }

public:
    void startCar() {                    // simple, essential interface
        engageIgnition();
        igniteFuel();
        cout << "Car started! Ready to drive." << endl;
    }
};

int main() {

    Car myCar;
    myCar.startCar();
    // Ignition engaged...
    // Fuel ignited...
    // Car started! Ready to drive.

    // myCar.igniteFuel();               // ERROR: hidden detail

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Hiding implementation details
│  ✔ Users work with a high-level interface; the inside is hidden to
│    reduce complexity
│  ✔ Like using a TV remote without knowing its circuit
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class TV {
private:
    int current = 1;
    void tuneFrequency(int ch) { current = ch; }     // hidden

public:
    void turnOn() { cout << "TV is now ON." << endl; }
    void turnOff() { cout << "TV is now OFF." << endl; }

    void changeChannel(int channel) {
        tuneFrequency(channel);
        cout << "Changing to channel " << current << "." << endl;
    }
};

class Engine {
public:
    void startEngine() { cout << "Engine started." << endl; }
    void stopEngine() { cout << "Engine stopped." << endl; }
    void accelerate(int speed) {
        cout << "Accelerating to " << speed << " km/h." << endl;
    }
};

int main() {

    TV myTV;
    myTV.turnOn();                       // TV is now ON.
    myTV.changeChannel(5);               // Changing to channel 5.
    myTV.turnOff();                      // TV is now OFF.

    Engine e;
    e.startEngine();                     // Engine started.
    e.accelerate(60);                    // Accelerating to 60 km/h.
    e.stopEngine();                      // Engine stopped.

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Showing only essential features
│  ✔ Give a simple interface for a complex system
│  ✔ You use a smartphone without knowing the network, antenna or
│    hardware details
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class Smartphone {
private:
    bool connectToTower() { return true; }           // hidden
    string encrypt(string s) { return "[" + s + "]"; }

public:
    void makeCall(string number) {
        if (connectToTower()) cout << "Calling " << number << "..." << endl;
    }

    void sendMessage(string number, string message) {
        cout << "To " << number << ": " << encrypt(message) << endl;
    }

    void browseInternet(string url) {
        cout << "Browsing to " << url << "..." << endl;
    }
};

int main() {

    Smartphone myPhone;
    myPhone.makeCall("98765-43210");             // Calling 98765-43210...
    myPhone.sendMessage("98765-43210", "Hello!");
    // To 98765-43210: [Hello!]
    myPhone.browseInternet("example.com");   // Browsing to example.com...

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Abstraction using an abstract class / interface (recap of file 11)
│  ✔ Pure virtual functions, abstract classes and interfaces are
│    explained IN DEPTH in 11_AbstractClass.cpp — read that first.
│  ✔ Here only the ABSTRACTION view: MusicPlayer knows only WHAT an
│    output device can do (play), never HOW (Bluetooth? wire?).
│  ✔ Player ko sirf "play() karo" pata hai. Speaker badlo, headphone
│    lagao — Player ka code nahi badalta. Yahi abstraction hai.
│
│      MusicPlayer ──uses──► AudioOutput  (WHAT: play)
│                                △     △
│                         Speaker       BluetoothHeadphone  (HOW)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class AudioOutput {                      // interface: only WHAT
public:
    virtual void play(const string& song) = 0;
    virtual ~AudioOutput() = default;
};

class Speaker : public AudioOutput {     // one HOW
public:
    void play(const string& song) override {
        cout << "Speaker (wired): " << song << endl;
    }
};

class BluetoothHeadphone : public AudioOutput {   // another HOW
public:
    void play(const string& song) override {
        cout << "pairing... connected. Headphone: " << song << endl;
    }
};

class MusicPlayer {
    AudioOutput& out;                    // knows only the interface

public:
    explicit MusicPlayer(AudioOutput& o) : out(o) {}
    void start(const string& song) { out.play(song); }
};

int main() {

    Speaker s;
    BluetoothHeadphone h;

    MusicPlayer p1(s);
    MusicPlayer p2(h);
    p1.start("Kesariya");                // Speaker (wired): Kesariya
    p2.start("Kesariya");
    // pairing... connected. Headphone: Kesariya

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Abstraction using header files
│  ✔ The .h file shows only WHAT the class offers (declarations)
│  ✔ The .cpp file has HOW it works (bodies). Users of a library often
│    get only the .h and a compiled file — they never see the code.
│  ✔ Example: you use  sqrt()  from <cmath>  without seeing its code
│
│      // ───── Weather.h ─────      (users see this)
│      class Weather {
│      public:
│          double getTemperature(const string& city);
│      };
│
│      // ───── Weather.cpp ─────    (hidden: API call, caching ...)
│
│  ✔ Below, all parts are in one file so it runs with Ctrl+Alt+N
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

// ───── Weather.h ─────
class Weather {
public:
    double getTemperature(const string& city);

private:
    double fetchFromServer(const string& city);
};

// ───── Weather.cpp ─────
double Weather::fetchFromServer(const string& city) {
    return city == "Delhi" ? 41.5 : 29.0;        // pretend API call
}

double Weather::getTemperature(const string& city) {
    return fetchFromServer(city);
}

// ───── main.cpp ─────
int main() {

    Weather w;
    cout << w.getTemperature("Delhi") << endl;   // 41.5
    cout << w.getTemperature("Pune") << endl;    // 29

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Abstraction vs Encapsulation
│
│   POINT           ABSTRACTION                 ENCAPSULATION
│   ──────────────  ──────────────────────────  ──────────────────────────
│   Idea            hide COMPLEXITY             hide DATA
│   Focus           WHAT the object does        HOW data is kept safe
│   Level           design level                implementation level
│   Achieved by     abstract class, interface,  private / protected +
│                   public methods              getters / setters
│   Question        "what should user see?"     "who can touch the data?"
│   Example         car pedals hide the engine  balance is private
│
│  ✔ They work TOGETHER: encapsulation is one of the tools used to get
│    abstraction
│  ✔ Below: the user sees only buy() (abstraction), and price / stock
│    are private with checks (encapsulation)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class Product {
private:
    string productName;                  // encapsulation: hidden data
    double price;
    int stock;

    double applyDiscount() const {       // abstraction: hidden logic
        return price > 1000 ? price * 0.9 : price;
    }

public:
    Product(string n, double p, int s) : productName(n), price(p), stock(s) {}

    void buy() {                         // the only thing users see
        if (stock == 0) { cout << "Out of stock" << endl; return; }
        stock--;
        cout << productName << " bought for " << applyDiscount() << endl;
    }
};

int main() {

    Product prod("Laptop", 50000, 1);
    prod.buy();                          // Laptop bought for 45000
    prod.buy();                          // Out of stock

    return 0;
}
