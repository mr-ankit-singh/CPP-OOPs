/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              ABSTRACT CLASSES, PURE VIRTUAL FUNCTIONS, INTERFACES         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Before this file
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ 10_VirtualFunction.cpp MUST be clear first: virtual, override,
 *    vtable, virtual destructor. Abstract class = virtual + one new idea.
 *
 *        08 Inheritance ─► 09 Polymorphism ─► 10 Virtual ─► 11 ABSTRACT
 *                                                           (you are here)
 *                                                               │
 *                                                  12 Abstraction (concept)
 *
 *  The problem first
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ We have a base class Shape. Every shape has an area... but what is
 *    the area of a "Shape"? There is NO correct answer.
 *
 *        class Shape {
 *        public:
 *            virtual double area() { return 0; }   // ✘ a fake answer
 *        };
 *
 *  ✔ This fake body causes 3 problems:
 *        1. Shape s;  is allowed → an object that means nothing
 *        2. a child FORGETS to override area() → silently returns 0,
 *           no error, wrong output (the worst kind of bug)
 *        3. the reader can't tell: "is 0 real, or a placeholder?"
 *
 *  ✔ Solution: tell C++ "Shape has NO body for area(). Every child MUST
 *    write one, and nobody may create a plain Shape."
 *
 *        virtual double area() = 0;      // ← PURE virtual function
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   DEFINITIONS  (easy words)                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ PURE VIRTUAL FUNCTION: a virtual function written with  = 0 . It
 *    says "this function EXISTS, but I give no body — every concrete
 *    child MUST give one."
 *
 *  ✔ ABSTRACT CLASS: a class that has AT LEAST ONE pure virtual function
 *    (its own or inherited and not yet overridden). You can NOT create
 *    its object. It exists only to be a PARENT.
 *
 *  ✔ CONCRETE CLASS: a normal class with NO pure virtual functions left.
 *    You CAN create its objects.
 *
 *  ✔ INTERFACE: C++ has no "interface" keyword. An interface is an
 *    abstract class with ONLY pure virtual functions (+ a virtual
 *    destructor) and NO data. It is a pure "list of promises".
 *
 *  ✔ Real-life misaal:
 *        - Abstract class = ghar ka NAKSHA (blueprint). Naksha me rehna
 *          possible nahi, par usse asli ghar (concrete class) bante hain.
 *        - Pure virtual = naukri ki "job description": "Driver ko gaadi
 *          chalani AANI chahiye" (WHAT). Kaise chalayega, yeh har driver
 *          khud dikhayega (HOW).
 *        - Interface = bijli ka SOCKET standard: koi bhi appliance jo
 *          is shape ka plug banaye, lag jaayega. Socket ko andar ki
 *          machine se koi matlab nahi.
 *
 *  Syntax:
 *        class Shape {                          // ABSTRACT class
 *        public:
 *            virtual double area() const = 0;   // pure virtual
 *            virtual ~Shape() = default;        // virtual destructor
 *        };
 *
 *        class Circle : public Shape {          // CONCRETE class
 *            double r;
 *        public:
 *            explicit Circle(double r) : r(r) {}
 *            double area() const override { return 3.14159 * r * r; }
 *        };
 *
 *        Shape s;                     ✘ error: Shape is abstract
 *        Circle c(2);                 ✔
 *        Shape* p = &c;               ✔ pointer to abstract: allowed
 *        Shape& ref = c;              ✔ reference to abstract: allowed
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   "= 0" — WHAT IT REALLY MEANS                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ "= 0" does NOT mean "returns 0" and does NOT mean "body is empty".
 *    It is just C++ grammar for "PURE — no body required here".
 *
 *        virtual void f() { }      ← body is EMPTY (does nothing).
 *                                    Still a normal virtual. Class is
 *                                    NOT abstract.
 *        virtual void f() = 0;     ← PURE. Class IS abstract.
 *
 *  ✔ Inside, the vtable row of a pure virtual points to a special error
 *    function (g++: __cxa_pure_virtual). The compiler stops you from
 *    creating objects, so normally that row is never used.
 *
 *     Shape's vtable                    Circle's vtable
 *     ┌──────────────────────────┐      ┌──────────────────────────┐
 *     │ area → (pure: no body) ✘ │      │ area → Circle::area   ✔  │
 *     │ ~    → ~Shape            │      │ ~    → ~Circle           │
 *     └──────────────────────────┘      └──────────────────────────┘
 *       a "hole" in the table →           all rows filled →
 *       can't make an object              objects allowed
 *
 *  ✔ Simple shabdon me: jab tak vtable me ek bhi "khaali row" hai, class
 *    abstract hai. Child saari khaali rows bhar de → concrete ban gaya.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THE BIG CONFUSION TABLE                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   THING             BODY IN BASE?   CHILD MUST     OBJECT OF THE CLASS?
 *                                     OVERRIDE?
 *   ────────────────  ──────────────  ─────────────  ────────────────────────
 *   normal function   yes             no (hides)     yes
 *   virtual function  yes             no (MAY)       yes
 *   pure virtual      no (= 0)        YES, to be     no — makes the class
 *   function          (optional one   concrete       abstract
 *                     outside)
 *
 *   KIND OF CLASS     PURE VIRTUALS   DATA / NORMAL  OBJECT?  USED FOR
 *                                     FUNCTIONS?
 *   ────────────────  ──────────────  ─────────────  ───────  ───────────────
 *   concrete class    none            yes            YES      real things
 *   abstract class    at least ONE    yes, allowed   no       common base
 *                                                             with some code
 *   interface         ALL functions   no data        no       pure contract
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ⚠ COMMON MYTHS  (sab ye galti karte hain)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   MYTH                                         TRUTH
 *   ───────────────────────────────────────────  ────────────────────────────
 *   "= 0 means the function returns 0"           ✘ it means PURE (no body)
 *   "abstract class needs an abstract keyword"   ✘ C++ has none; one = 0 is
 *                                                  enough
 *   "abstract class can't have a constructor"    ✘ it can (block 4); the
 *                                                  child's ctor calls it
 *   "abstract class can't have data / normal     ✘ it can have both
 *    functions"
 *   "a pure virtual function can't have a body"  ✘ it can (block 6)
 *   "can't make a pointer to an abstract class"  ✘ pointer / reference are
 *                                                  fine — that's the POINT
 *   "the child must override ALL pure virtuals"  ✘ only to become CONCRETE;
 *                                                  otherwise it is abstract
 *                                                  too (block 5)
 *   "abstract class = interface"                 ✘ interface is a SPECIAL
 *                                                  abstract class (no data,
 *                                                  all pure)
 *   "abstract class = abstraction"               ✘ abstraction is the IDEA;
 *                                                  abstract class is ONE TOOL
 *                                                  for it (file 12)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL TOPICS IN THIS FILE                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   1  The problem: a fake base body     ─► silent wrong answers
 *   2  The fix: pure virtual → abstract  ─► compiler forces the override
 *   3  What you can / can't do           ─► object ✘, pointer ✔, value ✘
 *   4  Constructor + data + normal fns   ─► an abstract class CAN have them
 *   5  Partly done child = still abstract ─► multi-level, row by row
 *   6  Pure virtual WITH a body          ─► default code children can call
 *   7  Pure virtual destructor           ─► abstract with nothing else pure
 *   8  Interface (pure abstract class)   ─► many interfaces on one class
 *   9  Template Method                   ─► abstract class with fixed steps
 *   10 Program to an interface           ─► Payment: add UPI, change nothing
 *   11 ⚠ Pure virtual call in ctor       ─► "pure virtual method called"
 *   12 Full example                      ─► Shape → Circle / Rect / Triangle
 *   13 Abstract class vs interface       ─► when to use which
 *
 *   + Interview points at the end
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  1) The problem — a FAKE body in the base class
│  ✔ Shape::area() returns 0 because "something must be returned".
│  ✔ Blob forgot to override area(). No error, no warning — it just
│    reports area 0. And  Shape s;  is allowed though it means nothing.
│  ✔ Compiler ko pata hi nahi ki "har shape ko area batana ZAROORI hai"
│    — humne kabhi bataya hi nahi.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Shape {
public:
    virtual double area() const { return 0; }    // ✘ fake answer
    virtual ~Shape() = default;
};

class Square : public Shape {
    double side;

public:
    explicit Square(double s) : side(s) {}
    double area() const override { return side * side; }
};

class Blob : public Shape {};                    // forgot area()!

int main() {

    Square sq(3);
    Blob b;
    Shape s;                             // allowed... but what IS it?

    const Shape* all[] = {&sq, &b, &s};
    for (const Shape* p : all) cout << p->area() << endl;
    // 9
    // 0     ← Blob: silent bug
    // 0     ← a "Shape" with area 0?

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  2) The fix — pure virtual function → abstract class ->
│      virtual ReturnType name(params) = 0;
│
│  ✔ Now the compiler KNOWS area() is compulsory:
│        Shape s;     → error: cannot declare variable 's' to be of
│                       abstract type 'Shape'
│        Blob b;      → error: ... abstract type 'Blob'
│                       note: 'virtual double Shape::area() const' is pure
│  ✔ The bug from block 1 can't even compile now. Galti run time se
│    compile time par aa gayi — yahi asli fayda hai.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Shape {                                    // ABSTRACT
public:
    virtual double area() const = 0;             // pure virtual
    virtual ~Shape() = default;
};

class Square : public Shape {                    // CONCRETE
    double side;

public:
    explicit Square(double s) : side(s) {}
    double area() const override { return side * side; }
};

class Circle : public Shape {                    // CONCRETE
    double r;

public:
    explicit Circle(double radius) : r(radius) {}
    double area() const override { return 3.14159 * r * r; }
};

class Blob : public Shape {};                    // still ABSTRACT

int main() {

    // Shape s;                          ✘ error: Shape is abstract
    // Blob b;                           ✘ error: Blob is abstract too

    Square sq(3);
    Circle c(1);
    const Shape* all[] = {&sq, &c};
    for (const Shape* p : all) cout << p->area() << endl;
    // 9
    // 3.14159

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  3) What you CAN and CAN'T do with an abstract class
│
│   ACTION                                   ALLOWED?  WHY
│   ───────────────────────────────────────  ────────  ───────────────────
│   Animal a;                                ✘         needs an object
│   new Animal()                             ✘         needs an object
│   Animal arr[3];                           ✘         3 objects
│   void f(Animal a)      (by value)         ✘         copy = an object
│   Animal g()            (return by value)  ✘         an object
│   Animal* p = new Dog;                     ✔         just an address
│   Animal& r = dog;                         ✔         just another name
│   void f(const Animal& a)                  ✔         no copy
│   vector<unique_ptr<Animal>>               ✔         pointers
│   Animal::staticFunction()                 ✔         no object needed
│
│  ✔ Ek line me: abstract class ka OBJECT nahi ban sakta, baaki sab
│    (pointer, reference, static members) chalta hai.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <memory>
#include <vector>
using namespace std;

class Animal {
public:
    virtual void sound() const = 0;
    static void info() { cout << "Animals make sounds" << endl; }
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void sound() const override { cout << "Woof" << endl; }
};

class Cat : public Animal {
public:
    void sound() const override { cout << "Meow" << endl; }
};

void hear(const Animal& a) { a.sound(); }        // ✔ by reference
// void bad(Animal a) {}                         ✘ by value: error

int main() {

    Animal::info();                      // Animals make sounds

    Dog d;
    hear(d);                             // Woof

    vector<unique_ptr<Animal>> pets;     // ✔ pointers to abstract
    pets.push_back(make_unique<Dog>());
    pets.push_back(make_unique<Cat>());
    for (const auto& p : pets) p->sound();
    // Woof
    // Meow

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  4) An abstract class CAN have a constructor, data and normal functions
│  ✔ Abstract ≠ empty. The base keeps the COMMON part (number plate,
│    receipt printing) and leaves only the DIFFERENT part pure.
│  ✔ "Object nahi ban sakta to constructor kyun?" → kyunki har Bike /
│    Truck object ke andar ek Vehicle HISSA hai. Usko initialize kaun
│    karega? Vehicle ka constructor — child ke constructor se call hota.
│
│      Truck object
│      ┌──────────────────────┐
│      │ Vehicle part: number │ ← built by Vehicle(n)   (first)
│      ├──────────────────────┤
│      │ Truck part           │ ← built by Truck(n)     (second)
│      └──────────────────────┘
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class Vehicle {                                  // abstract
protected:
    string number;                               // ✔ data

public:
    explicit Vehicle(const string& n) : number(n) {      // ✔ constructor
        cout << "Vehicle(" << number << ") built" << endl;
    }

    virtual int wheels() const = 0;              // pure: differs per type
    virtual double toll() const = 0;

    void receipt() const {                       // ✔ normal function that
        cout << number << ": " << wheels()       //   USES the pure ones
             << " wheels, toll Rs." << toll() << endl;
    }

    virtual ~Vehicle() = default;
};

class Bike : public Vehicle {
public:
    explicit Bike(const string& n) : Vehicle(n) {}
    int wheels() const override { return 2; }
    double toll() const override { return 0; }
};

class Truck : public Vehicle {
public:
    explicit Truck(const string& n) : Vehicle(n) {
        cout << "Truck part built" << endl;
    }
    int wheels() const override { return 6; }
    double toll() const override { return 350; }
};

int main() {

    Bike b("MH12-AB-1234");              // Vehicle(MH12-AB-1234) built
    Truck t("GJ05-ZZ-9999");             // Vehicle(GJ05-ZZ-9999) built
                                         // Truck part built
    b.receipt();                         // MH12-AB-1234: 2 wheels, toll Rs.0
    t.receipt();                         // GJ05-ZZ-9999: 6 wheels, toll Rs.350

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  5) A child that fills only SOME rows is STILL abstract
│  ✔ Abstractness is about the vtable "holes". A child becomes
│    concrete only when NO pure function is left unfilled.
│
│      Bird (abstract)          fly = 0     eat = 0     ← 2 holes
│        │
│      FlyingBird (abstract)    fly = 0     eat ✔       ← 1 hole left
│        │
│      Sparrow (CONCRETE)       fly ✔       eat ✔       ← 0 holes ✔
│
│  ✔ Useful pattern: the middle class writes the part that is common
│    to ITS children, and leaves the rest pure.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Bird {
public:
    virtual void fly() const = 0;
    virtual void eat() const = 0;
    virtual ~Bird() = default;
};

class FlyingBird : public Bird {                 // fills ONE row
public:
    void eat() const override { cout << "eats seeds" << endl; }
};                                               // fly() still pure

class Sparrow : public FlyingBird {              // fills the LAST row
public:
    void fly() const override { cout << "Sparrow flies low" << endl; }
};

class Eagle : public FlyingBird {
public:
    void fly() const override { cout << "Eagle flies high" << endl; }
    void eat() const override { cout << "eats fish" << endl; }   // replace
};

int main() {

    // Bird b;                           ✘ abstract (2 holes)
    // FlyingBird fb;                    ✘ abstract (fly still pure)

    Sparrow s;
    Eagle e;
    const Bird* birds[] = {&s, &e};
    for (const Bird* b : birds) {
        b->fly();
        b->eat();
    }
    // Sparrow flies low
    // eats seeds
    // Eagle flies high
    // eats fish

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  6) Pure virtual function WITH a body
│  ✔ Yes! "= 0" and a body can BOTH exist. The body is written OUTSIDE
│    the class. The class is STILL abstract and children MUST STILL
│    override — but they can call the shared code: Base::function()
│  ✔ Matlab: "override karna zaroori hai, par chaho to mera default
│    kaam bhi use kar sakte ho."
│
│      = 0       → decides: child MUST override, no objects of Logger
│      the body  → offers : common code, called only as Logger::log()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class Logger {
public:
    virtual void log(const string& msg) = 0;     // pure ...
    virtual ~Logger() = default;
};

void Logger::log(const string& msg) {            // ... WITH a body
    cout << "[LOG] " << msg << endl;
}

class FileLogger : public Logger {
public:
    void log(const string& msg) override {
        cout << "file  -> ";
        Logger::log(msg);                        // reuse the common part
    }
};

class ConsoleLogger : public Logger {
public:
    void log(const string& msg) override {       // its own way only
        cout << "console: " << msg << endl;
    }
};

int main() {

    // Logger l;                         ✘ still abstract
    FileLogger f;
    ConsoleLogger c;
    f.log("server started");             // file  -> [LOG] server started
    c.log("server started");             // console: server started

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  7) Pure virtual destructor ->
│      virtual ~Base() = 0;            // inside the class
│      Base::~Base() { }               // body is REQUIRED (outside)
│
│  ✔ Use: you want a class to be abstract, but it has NO other function
│    that makes sense as pure. Make the destructor pure.
│  ⚠ It MUST have a body: every child's destructor automatically calls
│    the base destructor at the end. No body → linker error
│    "undefined reference to Base::~Base()".
│  ✔ Children don't need to write a destructor — the compiler-made one
│    counts as an override.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Resource {                         // nothing else to make pure
public:
    virtual ~Resource() = 0;             // makes the class abstract
    void use() const { cout << "using resource" << endl; }
};

Resource::~Resource() {                  // REQUIRED body
    cout << "~Resource" << endl;
}

class Socket : public Resource {
public:
    ~Socket() override { cout << "~Socket" << endl; }
};

class File : public Resource {};         // no dtor written → still OK

int main() {

    // Resource r;                       ✘ abstract
    Resource* r = new Socket();
    r->use();                            // using resource
    delete r;
    // ~Socket
    // ~Resource

    File f;                              // File is concrete
    f.use();                             // using resource
    return 0;                            // ~Resource   (f destroyed)
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  8) Interface = pure abstract class ->
│      class IPrintable {
│      public:
│          virtual void print() const = 0;
│          virtual ~IPrintable() = default;
│      };
│
│  ✔ Definition: only pure virtual functions + a virtual destructor,
│    NO data. It only says WHAT a class can do ("can print", "can save").
│  ✔ Naming habit: I prefix (IPrintable) or -able suffix (Printable).
│  ✔ One class can implement MANY interfaces. That's safe multiple
│    inheritance — interfaces have no data, so no diamond problem.
│
│              IPrintable        ISaveable
│                   △                △
│                   └──── Report ────┘     "Report can print AND save"
│
│  ✔ Jaise ek insaan ke paas Driving licence + Swimming certificate:
│    har certificate ek "interface" — batata hai woh kya kar sakta hai.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class IPrintable {
public:
    virtual void print() const = 0;
    virtual ~IPrintable() = default;
};

class ISaveable {
public:
    virtual bool save(const string& path) const = 0;
    virtual ~ISaveable() = default;
};

class Report : public IPrintable, public ISaveable {
    string title;

public:
    explicit Report(string t) : title(t) {}
    void print() const override { cout << "Report: " << title << endl; }
    bool save(const string& path) const override {
        cout << "saving '" << title << "' to " << path << endl;
        return true;
    }
};

class Photo : public IPrintable {                // only ONE interface
public:
    void print() const override { cout << "Photo: [image]" << endl; }
};

void printAll(const IPrintable* items[], int n) {    // knows only print()
    for (int i = 0; i < n; ++i) items[i]->print();
}

void backup(const ISaveable& s) { s.save("D:/backup"); }

int main() {

    Report r("Sales Q3");
    Photo p;

    const IPrintable* printables[] = {&r, &p};
    printAll(printables, 2);
    // Report: Sales Q3
    // Photo: [image]

    backup(r);                           // saving 'Sales Q3' to D:/backup
    // backup(p);                        ✘ error: Photo is not ISaveable

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  9) Template Method — the classic use of an ABSTRACT class
│  ✔ The base FIXES the order of steps in a normal (non-virtual)
│    function. Each step that differs is pure virtual. Children fill
│    the steps but can't change the order.
│  ✔ Jaise exam ka format fixed: (1) naam likho (2) answers (3) sign.
│    Har student apne answers likhta hai, format nahi badal sakta.
│
│      play()  (fixed, in base)
│        ├── start()   ← pure, child writes
│        ├── turns()   ← pure, child writes
│        └── finish()  ← common code, in base
│
│  ✔ This needs an abstract CLASS (not an interface) because the base
│    has real code (play, finish). → see 19_DesignPatterns.cpp too
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Game {
public:
    void play() {                        // NOT virtual: order is fixed
        start();
        turns();
        finish();
    }
    virtual ~Game() = default;

protected:
    virtual void start() = 0;            // steps that differ
    virtual void turns() = 0;
    void finish() { cout << "  Game over. Thanks for playing!" << endl; }
};

class Chess : public Game {
protected:
    void start() override { cout << "Chess: set up 32 pieces" << endl; }
    void turns() override { cout << "  white and black move" << endl; }
};

class Ludo : public Game {
protected:
    void start() override { cout << "Ludo: 4 players, 16 tokens" << endl; }
    void turns() override { cout << "  roll the dice, move" << endl; }
};

int main() {

    Chess c;
    Ludo l;
    Game* games[] = {&c, &l};
    for (Game* g : games) g->play();
    // Chess: set up 32 pieces
    //   white and black move
    //   Game over. Thanks for playing!
    // Ludo: 4 players, 16 tokens
    //   roll the dice, move
    //   Game over. Thanks for playing!

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  10) "Program to an interface" — the REAL reason abstract classes exist
│  ✔ checkout() depends only on the PaymentMethod interface. It never
│    names Card / UPI / Wallet.
│  ✔ Kal "CryptoPay" aaya? Ek nayi class likho — checkout() ki ek line
│    bhi nahi badlegi. (Open/Closed + Dependency Inversion, file 18)
│
│        checkout(order) ───uses───► PaymentMethod  (interface)
│                                        △   △   △
│                                     Card  UPI  Wallet   ← plug in any
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class PaymentMethod {
public:
    virtual string name() const = 0;
    virtual bool pay(double amount) = 0;
    virtual ~PaymentMethod() = default;
};

class Card : public PaymentMethod {
public:
    string name() const override { return "Card"; }
    bool pay(double amount) override {
        cout << "  swiping card for Rs." << amount << endl;
        return true;
    }
};

class UPI : public PaymentMethod {
public:
    string name() const override { return "UPI"; }
    bool pay(double amount) override {
        cout << "  sending UPI request of Rs." << amount << endl;
        return true;
    }
};

class Wallet : public PaymentMethod {
    double balance;

public:
    explicit Wallet(double b) : balance(b) {}
    string name() const override { return "Wallet"; }
    bool pay(double amount) override {
        if (amount > balance) {
            cout << "  wallet: not enough balance" << endl;
            return false;
        }
        balance -= amount;
        cout << "  wallet paid, left Rs." << balance << endl;
        return true;
    }
};

void checkout(double amount, PaymentMethod& method) {   // knows NO class
    cout << "Paying with " << method.name() << ":" << endl;
    cout << (method.pay(amount) ? "  SUCCESS" : "  FAILED") << endl;
}

int main() {

    vector<unique_ptr<PaymentMethod>> methods;
    methods.push_back(make_unique<Card>());
    methods.push_back(make_unique<UPI>());
    methods.push_back(make_unique<Wallet>(300));

    for (auto& m : methods) checkout(499, *m);
    // Paying with Card:
    //   swiping card for Rs.499
    //   SUCCESS
    // Paying with UPI:
    //   sending UPI request of Rs.499
    //   SUCCESS
    // Paying with Wallet:
    //   wallet: not enough balance
    //   FAILED

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  11) ⚠ Calling a pure virtual function from the base constructor
│  ✔ From file 10: inside Base() the vptr points to BASE's vtable. For
│    a pure function that row is the "hole" → calling it there
│    (indirectly) crashes:  "pure virtual method called"  + abort.
│
│      class Base {
│      public:
│          Base() { init(); }          // calls setup() indirectly
│          void init() { setup(); }    // → row "setup" in Base's vtable
│          virtual void setup() = 0;   // → HOLE → crash at run time
│      };
│
│  ✔ A DIRECT call  Base() { setup(); }  gets a warning / link error.
│  ✔ Fix: do the setup AFTER construction (a separate init() called by
│    the user, or a factory function that builds and then sets up).
│  ✔ This block shows the FIX (the crash version is only above).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <memory>
using namespace std;

class Plugin {
public:
    virtual void setup() = 0;
    virtual ~Plugin() = default;

    template <typename T>
    static unique_ptr<Plugin> create() { // factory: build first ...
        unique_ptr<Plugin> p = make_unique<T>();
        p->setup();                      // ... then call virtual (safe)
        return p;
    }
};

class AudioPlugin : public Plugin {
public:
    AudioPlugin() { cout << "AudioPlugin built" << endl; }
    void setup() override { cout << "AudioPlugin setup done" << endl; }
};

int main() {

    auto p = Plugin::create<AudioPlugin>();
    // AudioPlugin built
    // AudioPlugin setup done

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  12) Full example — Shape hierarchy (everything together)
│  ✔ abstract base with pure functions + a normal function using them
│  ✔ virtual destructor + unique_ptr → everything freed correctly
│  ✔ adding a new shape needs NO change in printAll()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class Shape {
public:
    virtual double area() const = 0;
    virtual string name() const = 0;
    void describe() const {              // normal function, uses pure ones
        cout << name() << " area = " << area() << endl;
    }
    virtual ~Shape() = default;
};

class Rectangle : public Shape {
    double width, height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}
    double area() const override { return width * height; }
    string name() const override { return "Rectangle"; }
};

class Circle : public Shape {
    double radius;

public:
    explicit Circle(double r) : radius(r) {}
    double area() const override { return 3.14159 * radius * radius; }
    string name() const override { return "Circle"; }
};

class Triangle : public Shape {
    double base, height;

public:
    Triangle(double b, double h) : base(b), height(h) {}
    double area() const override { return 0.5 * base * height; }
    string name() const override { return "Triangle"; }
};

void printAll(const vector<unique_ptr<Shape>>& shapes) {
    double total = 0;
    for (const auto& s : shapes) {
        s->describe();
        total += s->area();
    }
    cout << "Total = " << total << endl;
}

int main() {

    vector<unique_ptr<Shape>> shapes;
    shapes.push_back(make_unique<Rectangle>(10.0, 5.0));
    shapes.push_back(make_unique<Circle>(7.0));
    shapes.push_back(make_unique<Triangle>(6.0, 4.0));

    printAll(shapes);
    // Rectangle area = 50
    // Circle area = 153.938
    // Triangle area = 12
    // Total = 215.938

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  13) Abstract class vs Interface — when to use which?
│
│   POINT               ABSTRACT CLASS               INTERFACE
│   ──────────────────  ───────────────────────────  ─────────────────────
│   pure functions      at least one                 ALL
│   normal functions    yes                          no
│   data members        yes                          no
│   constructor         yes (useful)                 nothing to set up
│   a class can have    one (usually)                MANY
│   relation            "IS-A kind of"               "CAN-DO"
│                       (Truck IS-A Vehicle)         (Report CAN print)
│   use when            children share code / data   only a promise of
│                                                    behaviour
│
│  ✔ Decision:
│        common code / data to share?  ─ yes ─► abstract class
│                  │
│                  no
│                  ▼
│        only "what it can do"?        ─ yes ─► interface
│
│  ✔ Mix both: abstract class for the main family + interfaces for
│    extra abilities (below: Dog IS-A Animal, and CAN be trained).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class Animal {                                   // abstract class
protected:
    string name;                                 // shared data

public:
    explicit Animal(string n) : name(n) {}
    void sleep() const { cout << name << " sleeps" << endl; }   // shared
    virtual void sound() const = 0;
    virtual ~Animal() = default;
};

class ITrainable {                               // interface
public:
    virtual void doTrick() const = 0;
    virtual ~ITrainable() = default;
};

class Dog : public Animal, public ITrainable {
public:
    explicit Dog(string n) : Animal(n) {}
    void sound() const override { cout << name << ": Woof" << endl; }
    void doTrick() const override { cout << name << " rolls over" << endl; }
};

class Cat : public Animal {                      // not trainable
public:
    explicit Cat(string n) : Animal(n) {}
    void sound() const override { cout << name << ": Meow" << endl; }
};

void showTrick(const ITrainable& t) { t.doTrick(); }

int main() {

    Dog d("Bruno");
    Cat c("Kitty");

    d.sound();                           // Bruno: Woof
    c.sound();                           // Kitty: Meow
    c.sleep();                           // Kitty sleeps
    showTrick(d);                        // Bruno rolls over
    // showTrick(c);                     ✘ error: Cat is not ITrainable

    return 0;
}


/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   🧠 CONFUSION KILLER — read this when you get stuck                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Ask these questions about any class:
 *
 *        Does it (or a parent) have a "= 0" function that is NOT yet
 *        overridden in this class or above?
 *              │
 *       ┌──────┴──────┐
 *      YES            NO
 *       │              │
 *    ABSTRACT       CONCRETE  → objects allowed
 *       │
 *       ├─ has data / normal functions? → "abstract class"
 *       └─ only "= 0" functions, no data → "interface"
 *
 *  virtual vs pure virtual in ONE line each:
 *        virtual void f() { ... }   "here is a default — change it if you
 *                                    want"
 *        virtual void f() = 0;      "no default — you MUST write it"
 *
 *  abstraction vs abstract class:
 *        abstraction     = the IDEA "show WHAT, hide HOW" (file 12)
 *        abstract class  = one C++ TOOL to build that idea
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   🎯 INTERVIEW POINTS                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Q1  What is an abstract class?
 *      → A class with at least one pure virtual function (= 0) not yet
 *        overridden. You can't create its object; it is used as a base.
 *
 *  Q2  Why can't we create an object of an abstract class?
 *      → One of its functions has no body (a hole in its vtable).
 *        Calling it on such an object would mean nothing, so the
 *        compiler stops you.
 *
 *  Q3  Then why are pointers / references allowed?
 *      → They create no object. At run time they point to a CONCRETE
 *        child whose vtable is complete. That's the whole point:
 *        one Shape* for every kind of shape.
 *
 *  Q4  Can an abstract class have a constructor? Data? Normal functions?
 *      → Yes, all three. The constructor sets up the base part of every
 *        child object and is called from the child's constructor.
 *
 *  Q5  Can a pure virtual function have a body?
 *      → Yes, defined outside the class. The class stays abstract;
 *        children must still override, and may call Base::f().
 *
 *  Q6  What if a child doesn't override all pure virtual functions?
 *      → The child is abstract too. Only a class with no pure functions
 *        left is concrete.
 *
 *  Q7  What is a pure virtual destructor? Why does it need a body?
 *      → virtual ~Base() = 0; makes a class abstract when nothing else
 *        should be pure. It needs a body because every child's
 *        destructor calls the base destructor.
 *
 *  Q8  Abstract class vs interface?
 *      → Interface: only pure virtual functions, no data (a contract).
 *        Abstract class: may also share data and code. A class can
 *        implement many interfaces.
 *
 *  Q9  Does C++ have an "interface" or "abstract" keyword?
 *      → No. Both are made with pure virtual functions.
 *
 *  Q10 Abstraction vs abstract class?
 *      → Abstraction is the design idea (show WHAT, hide HOW).
 *        An abstract class is one way to implement it in C++.
 *
 *  Q11 What does "pure virtual method called" mean?
 *      → A pure virtual function was called while the base part was
 *        being built / destroyed (usually indirectly from a ctor or
 *        dtor). Don't call virtual functions from constructors.
 *
 *  KEY TAKEAWAYS
 *  ────────────────────────────────────────────────────────────────────────────
 *   = 0                     ─► PURE: no body needed, child MUST write it
 *   abstract class          ─► ≥ 1 pure function left → no objects
 *   concrete class          ─► no pure function left → objects OK
 *   interface               ─► all pure, no data → "can-do" contract
 *   pointer / reference     ─► always allowed to an abstract class
 *   always                  ─► virtual destructor in the base
 *   real use                ─► program to an interface, Template Method
 */
