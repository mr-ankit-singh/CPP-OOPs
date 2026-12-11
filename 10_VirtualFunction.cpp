/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            VIRTUAL FUNCTIONS                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Before this file
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ 08_Inheritance.cpp  → Base / Derived, upcasting (Base* p = &child)
 *  ✔ 09_Polymorphism.cpp → "many forms", compile-time vs run-time
 *  ✔ This file explains the ENGINE of run-time polymorphism: virtual
 *  ✔ Next file 11_AbstractClass.cpp builds on this (pure virtual = 0)
 *
 *        08 Inheritance ─► 09 Polymorphism ─► 10 VIRTUAL ─► 11 Abstract
 *                                              (you are here)
 *
 *  The problem first
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A BASE pointer can point to a CHILD object (a Dog IS an Animal):
 *
 *        Animal* p = new Dog();
 *        p->speak();          // what should print? "Woof" obviously...
 *
 *  ✔ But WITHOUT virtual, C++ prints the ANIMAL version. Why?
 *    The compiler looks only at the POINTER's type (Animal*) while
 *    compiling. It does not know (or care) what is really inside.
 *
 *  ✔ Socho ek dabba (box) jispe sticker laga hai "ANIMAL". Andar asal
 *    me ek DOG baitha hai.
 *        - without virtual → compiler sirf STICKER padhta hai  → Animal
 *        - with virtual    → program dabba KHOL ke dekhta hai  → Dog
 *
 *              sticker (pointer type)          inside (object type)
 *            ┌───────────────────────┐       ┌─────────────────────┐
 *        p ─►│  Animal*              │ ────► │   Dog object        │
 *            └───────────────────────┘       └─────────────────────┘
 *              normal function:                virtual function:
 *              decided by THIS                 decided by THIS
 *
 *  What is a virtual function?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: a virtual function is a base class function that the
 *    child can REPLACE, and the replacement is used EVEN when you call
 *    it through a base pointer or reference.
 *  ✔ Easy words: "virtual" tells C++ — "don't decide now; when the
 *    program runs, check the REAL object and call ITS version."
 *
 *  Syntax:
 *        class Base {
 *        public:
 *            virtual void show();          // "virtual" only in the BASE
 *            virtual ~Base() = default;    // and a virtual destructor
 *        };
 *        class Derived : public Base {
 *        public:
 *            void show() override;         // "override" in the child
 *        };
 *
 *  Two words you must know
 *  ────────────────────────────────────────────────────────────────────────────
 *   WORD              EASY MEANING                     DECIDED BY
 *   ────────────────  ───────────────────────────────  ─────────────────────
 *   STATIC binding    the function is chosen while     the POINTER / variable
 *   (early binding)   COMPILING                        type
 *   DYNAMIC binding   the function is chosen while     the REAL OBJECT type
 *   (late binding)    the program RUNS                 (only for virtual)
 *
 *  ✔ Run-time polymorphism needs ALL THREE:
 *        1. inheritance        (Dog : public Animal)
 *        2. virtual in base    (virtual void speak())
 *        3. call through a POINTER or REFERENCE  (Animal* / Animal&)
 *    Ek bhi missing → normal (static) call ho jaayega.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL TOPICS IN THIS FILE                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   THE IDEA
 *   ────────
 *   1  The problem: no virtual         ─► base pointer calls base version
 *   2  The fix: virtual                ─► the real object's version runs
 *   3  Pointer type vs object type     ─► who decides, in every case
 *   4  Why it is useful                ─► one function for ALL children
 *
 *   HOW IT WORKS
 *   ────────────
 *   5  vtable and vptr                 ─► the hidden table + pointer
 *   6  Step by step: p->speak()        ─► what the CPU really does
 *
 *   WRITING IT CORRECTLY
 *   ────────────────────
 *   7  override and final              ─► let the compiler check you
 *   8  ⚠ Hiding by mistake             ─► wrong signature = no override
 *   9  ⚠ Object, not pointer → slicing ─► virtual does nothing
 *   10 Rules of virtual functions      ─► what can / can't be virtual
 *   11 Calling the base version        ─► Base::show() inside override
 *
 *   DESTRUCTORS AND TRAPS
 *   ─────────────────────
 *   12 Virtual destructor  ⭐          ─► delete through a base pointer
 *   13 ⚠ Virtual call in ctor / dtor   ─► child version does NOT run
 *   14 ⚠ Default arguments             ─► taken from the POINTER type
 *   15 Cost of virtual                 ─► vptr per object, one jump
 *
 *   + Interview points at the end
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  1) The problem — NO virtual (static binding)
│  ✔ p is an Animal* that points to a Dog. speak() is NOT virtual, so
│    the compiler fixes the call to Animal::speak() while compiling.
│  ✔ Dog ka apna speak() hai, phir bhi Animal wala chala — kyunki
│    compiler ne sirf "sticker" (Animal*) dekha.
│
│      p->speak()   compiler: "p is Animal*"  → Animal::speak()  ✘
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Animal {
public:
    void speak() { cout << "Animal makes a sound" << endl; }   // NOT virtual
};

class Dog : public Animal {
public:
    void speak() { cout << "Dog says Woof" << endl; }
};

int main() {

    Dog d;
    d.speak();                           // Dog says Woof   (object: OK)

    Animal* p = &d;                      // base pointer → Dog object
    p->speak();                          // Animal makes a sound   ✘

    Animal& r = d;                       // base reference → same issue
    r.speak();                           // Animal makes a sound   ✘

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  2) The fix — add "virtual" in the BASE (dynamic binding)
│  ✔ Only ONE word changed: virtual. Now the call is decided at RUN
│    time by looking at the real object → Dog::speak()
│  ✔ "override" in Dog is optional but always write it (block 7)
│
│      p->speak()   program: "p points to a Dog" → Dog::speak()  ✔
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Animal {
public:
    virtual void speak() { cout << "Animal makes a sound" << endl; }
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void speak() override { cout << "Dog says Woof" << endl; }
};

class Cat : public Animal {
public:
    void speak() override { cout << "Cat says Meow" << endl; }
};

int main() {

    Dog d;
    Cat c;

    Animal* p = &d;
    p->speak();                          // Dog says Woof    ✔

    p = &c;                              // SAME pointer, new object
    p->speak();                          // Cat says Meow    ✔

    Animal& r = d;
    r.speak();                           // Dog says Woof    ✔ (reference)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  3) Pointer type vs object type — who decides? (the full table)
│
│   HOW YOU CALL               FUNCTION IS      WHICH VERSION RUNS
│   ─────────────────────────  ───────────────  ───────────────────────────
│   obj.f()   (plain object)   anything         the object's own class
│   ptr->f()  / ref.f()        NOT virtual      the POINTER's class
│   ptr->f()  / ref.f()        virtual          the REAL OBJECT's class ✔
│   ptr->Base::f()             virtual          Base (you forced it)
│
│  ✔ Yaad rakho: virtual + pointer/reference = real object decides.
│    Baaki har case me type (sticker) decide karta hai.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Base {
public:
    void normal() { cout << "Base::normal" << endl; }
    virtual void virt() { cout << "Base::virt" << endl; }
    virtual ~Base() = default;
};

class Child : public Base {
public:
    void normal() { cout << "Child::normal" << endl; }      // hides
    void virt() override { cout << "Child::virt" << endl; } // overrides
};

int main() {

    Child obj;
    Base* ptr = &obj;

    obj.normal();                        // Child::normal  (object)
    obj.virt();                          // Child::virt    (object)

    ptr->normal();                       // Base::normal   (pointer type)
    ptr->virt();                         // Child::virt    (real object) ✔

    ptr->Base::virt();                   // Base::virt     (forced)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  4) Why is it useful? ONE function works for ALL children
│  ✔ makeAllSpeak() only knows "Animal". It works for Dog, Cat, Cow —
│    even for a class written NEXT YEAR. No if-else on the type!
│  ✔ Bina virtual ke likhna padta:
│        if (type == "dog") ... else if (type == "cat") ...
│    Har naye animal par yeh function badalna padta. Virtual se nahi.
│  ✔ The choice can even depend on run-time input (makeAnimal below)
│    — the compiler can't know it, but virtual still works.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <memory>
#include <vector>
using namespace std;

class Animal {
public:
    virtual void speak() const { cout << "..." << endl; }
    virtual ~Animal() = default;
};
class Dog : public Animal {
public:
    void speak() const override { cout << "Woof" << endl; }
};
class Cat : public Animal {
public:
    void speak() const override { cout << "Meow" << endl; }
};
class Cow : public Animal {                       // added later — nothing
public:                                           // else needs a change
    void speak() const override { cout << "Moo" << endl; }
};

void makeAllSpeak(const vector<unique_ptr<Animal>>& zoo) {
    for (const auto& a : zoo) a->speak();         // no type checks at all
}

unique_ptr<Animal> makeAnimal(int choice) {       // decided at RUN time
    if (choice == 1) return make_unique<Dog>();
    if (choice == 2) return make_unique<Cat>();
    return make_unique<Cow>();
}

int main() {

    int userChoices[] = {2, 1, 3};                // pretend: from cin
    vector<unique_ptr<Animal>> zoo;
    for (int c : userChoices) zoo.push_back(makeAnimal(c));

    makeAllSpeak(zoo);
    // Meow
    // Woof
    // Moo

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  5) vtable and vptr — how virtual works INSIDE
│
│  ✔ Definition — vtable (virtual table): a hidden table the compiler
│    makes, ONE PER CLASS that has virtual functions. Each row holds
│    the address of the function that class should use.
│  ✔ Definition — vptr (virtual pointer): a hidden pointer the compiler
│    puts inside EVERY OBJECT of such a class. It points to the vtable
│    of the object's REAL class. It is set by the constructor.
│  ✔ Socho: har class ka ek "phone directory" (vtable), aur har object
│    ki jeb me us directory ka pata (vptr).
│
│     Animal's vtable          Dog's vtable             Cat's vtable
│     ┌──────────────────┐     ┌──────────────────┐     ┌────────────────┐
│     │speak→Animal::spk │     │speak→Dog::speak  │     │speak→Cat::speak│
│     │eat  →Animal::eat │     │eat  →Animal::eat │     │eat  →Cat::eat  │
│     │~    →~Animal     │     │~    →~Dog        │     │~    →~Cat      │
│     └──────────────────┘     └──────────────────┘     └────────────────┘
│              ▲                        ▲                       ▲
│        ┌─────┴─────┐            ┌─────┴─────┐           ┌─────┴─────┐
│        │ vptr      │            │ vptr      │           │ vptr      │
│        │ age       │            │ age       │           │ age       │
│        └───────────┘            └───────────┘           └───────────┘
│        Animal object            Dog object              Cat object
│
│  ✔ Dog did NOT override eat() → its row still points to Animal::eat
│  ✔ Every object becomes bigger by ONE pointer (8 bytes on 64-bit)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class NoVirtual {
    int age = 0;

public:
    void speak() {}
};

class Animal {
    int age = 0;

public:
    virtual void speak() { cout << "..." << endl; }
    virtual void eat() { cout << "Animal eats" << endl; }
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void speak() override { cout << "Woof" << endl; }    // row replaced
};                                                      // eat() row kept

int main() {

    cout << sizeof(NoVirtual) << endl;   // 4   (just the int)
    cout << sizeof(Animal) << endl;      // 16  (vptr 8 + int 4 + padding 4)
    cout << sizeof(Dog) << endl;         // 16  (same: ONE vptr per object)

    Dog d;
    Animal* p = &d;
    p->speak();                          // Woof         (Dog's row)
    p->eat();                            // Animal eats  (inherited row)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  6) Step by step — what happens on  p->speak()
│
│      Animal* p = new Dog();
│
│      (a) Dog's constructor runs → sets  vptr = &Dog's vtable
│      (b) p->speak() is compiled as: "take p's vptr, read row 0, jump"
│
│            p ──► [ vptr ]──► Dog's vtable
│                               row 0: speak ──► Dog::speak()  ──► "Woof"
│
│      ✔ The compiler doesn't know it's a Dog. It only writes "jump to
│        row 0 of whatever table vptr points to". The OBJECT carries the
│        answer. Isliye isko LATE binding kehte hain.
│
│  ✔ Below: the same call line runs 3 different functions, because 3
│    objects carry 3 different vptrs.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Shape {
    virtual const char* name() const { return "Shape"; }
    virtual ~Shape() = default;
};
struct Circle : Shape {
    const char* name() const override { return "Circle"; }
};
struct Square : Shape {
    const char* name() const override { return "Square"; }
};

void whoAreYou(const Shape& s) {         // ONE line of machine code here
    cout << "I am a " << s.name() << endl;
}

int main() {

    Shape sh;
    Circle c;
    Square sq;

    whoAreYou(sh);                       // I am a Shape
    whoAreYou(c);                        // I am a Circle
    whoAreYou(sq);                       // I am a Square

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  7) override and final (C++11) ->
│      void speak() override;          // "I am replacing a base virtual"
│      void speak() override final;    // "...and nobody below may again"
│      class Leaf final : public Base  // "nobody may inherit from me"
│
│  ✔ Definition — override: asks the compiler to CHECK that this really
│    replaces a virtual function of the base. A typo → compile error.
│  ✔ Definition — final: STOPS further overriding (on a function) or
│    further inheriting (on a class).
│  ✔ override likhna = compiler ko chowkidaar banana. Galat spelling,
│    galat parameter, const bhoola → turant error, chupa bug nahi.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Base {
public:
    virtual void draw() const { cout << "Base draw" << endl; }
    virtual void save() { cout << "Base save" << endl; }
    virtual ~Base() = default;
};

class Middle : public Base {
public:
    void draw() const override { cout << "Middle draw" << endl; }
    void save() override final { cout << "Middle save (final)" << endl; }

    // void drwa() const override {}     ✘ error: no base function 'drwa'
    // void draw() override {}           ✘ error: const missing → no match
};

class Bottom final : public Middle {
public:
    void draw() const override { cout << "Bottom draw" << endl; }
    // void save() override {}           ✘ error: save is final in Middle
};

// class Below : public Bottom {};       ✘ error: Bottom is final

int main() {

    Bottom b;
    Base* p = &b;
    p->draw();                           // Bottom draw
    p->save();                           // Middle save (final)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  8) ⚠ Hiding by mistake — the signature must match EXACTLY
│  ✔ Override happens only if name + parameters + const are the SAME.
│    A small difference makes a NEW function that HIDES the base one,
│    and the base pointer quietly calls the BASE version.
│
│   BASE                         CHILD                    RESULT
│   ───────────────────────────  ───────────────────────  ──────────────
│   virtual void area(int)       void area(int)           override ✔
│   virtual void area(int)       void area(double)        HIDES ✘
│   virtual void show() const    void show()              HIDES ✘
│   void info()  (not virtual)   void info()              HIDES ✘
│
│  ✔ g++ -Wall warns "was hidden" below — that is exactly the point.
│    Fix: always write override → these become compile errors.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Base {
public:
    virtual void area(int x) { cout << "Base area(int) " << x << endl; }
    virtual void show() const { cout << "Base show" << endl; }
    virtual ~Base() = default;
};

class Child : public Base {
public:
    void area(double x) { cout << "Child area(double) " << x << endl; }
    void show() { cout << "Child show" << endl; }       // const missing
};

class GoodChild : public Base {
public:
    void area(int x) override { cout << "GoodChild area " << x << endl; }
    void show() const override { cout << "GoodChild show" << endl; }
};

int main() {

    Child c;
    Base* p = &c;
    p->area(5);                          // Base area(int) 5   ✘ hidden
    p->show();                           // Base show          ✘ hidden

    GoodChild g;
    p = &g;
    p->area(5);                          // GoodChild area 5   ✔
    p->show();                           // GoodChild show     ✔

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  9) ⚠ Virtual needs a pointer / reference — by VALUE = slicing
│  ✔ Definition — object slicing: copying a child object INTO a base
│    object. Only the base part is copied; the child part is "sliced
│    off", and the copy is a REAL Base (with Base's vptr).
│
│      Dog object               Animal copy (by value)
│      ┌──────────────┐         ┌──────────────┐
│      │ Animal part  │ ──────► │ Animal part  │  vptr → Animal's vtable
│      ├──────────────┤         └──────────────┘
│      │ Dog part     │  ✂ cut off
│      └──────────────┘
│
│  ✔ Isliye polymorphic objects ko hamesha  const Base&  ya  Base*  se
│    pass karo, kabhi  Base  (by value) se nahi.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Animal {
public:
    virtual void speak() const { cout << "Animal sound" << endl; }
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void speak() const override { cout << "Woof" << endl; }
};

void byValue(Animal a)            { a.speak(); }   // ✘ slices
void byReference(const Animal& a) { a.speak(); }   // ✔
void byPointer(const Animal* a)   { a->speak(); }  // ✔

int main() {

    Dog d;
    byValue(d);                          // Animal sound   ✘ (sliced)
    byReference(d);                      // Woof           ✔
    byPointer(&d);                       // Woof           ✔

    Animal copy = d;                     // slicing in a plain assignment
    copy.speak();                        // Animal sound

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  10) Rules of virtual functions
│   RULE                                            WHY
│   ──────────────────────────────────────────────  ──────────────────────
│   1. write "virtual" in the BASE; children don't  the base decides
│      need to repeat it (write override instead)
│   2. once virtual, ALWAYS virtual in all lower    the vtable row stays
│      classes (grand-children too)
│   3. a CONSTRUCTOR can't be virtual               no object / vptr yet
│   4. a DESTRUCTOR should be virtual in a base     see block 12
│   5. a STATIC function can't be virtual           no object, no vptr
│   6. a virtual function CAN be private; children  access ≠ overriding
│      can still override it
│   7. a FRIEND function can't be virtual           it's not a member
│   8. a template member function can't be virtual  unknown vtable size
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class A {
public:
    virtual void hello() { cout << "A" << endl; }
    // static virtual void s();          ✘ rule 5
    // virtual A() {}                    ✘ rule 3
    void callSecret() { secret(); }      // public door to a private virtual
    virtual ~A() = default;

private:
    virtual void secret() { cout << "A secret" << endl; }
};

class B : public A {
public:
    void hello() override { cout << "B" << endl; }       // no "virtual"
};

class C : public B {
public:
    void hello() override { cout << "C" << endl; }       // still virtual

private:
    void secret() override { cout << "C secret" << endl; }  // rule 6
};

int main() {

    C c;
    A* pa = &c;
    B* pb = &c;
    pa->hello();                         // C          (rule 2)
    pb->hello();                         // C
    pa->callSecret();                    // C secret   (rule 6)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  11) Calling the BASE version inside an override
│  ✔ An override REPLACES the base function. If you want to ADD to it
│    (not throw it away), call it yourself:  Base::function()
│  ✔ Jaise base ne kaam ka 80% kar diya; child bas apna 20% jodta hai.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class Employee {
protected:
    string name;

public:
    explicit Employee(string n) : name(n) {}
    virtual void print() const { cout << "Name: " << name << endl; }
    virtual ~Employee() = default;
};

class Manager : public Employee {
    int teamSize;

public:
    Manager(string n, int t) : Employee(n), teamSize(t) {}
    void print() const override {
        Employee::print();               // reuse the base part
        cout << "Team: " << teamSize << " people" << endl;   // add more
    }
};

int main() {

    Manager m("Shivani", 5);
    const Employee& e = m;
    e.print();
    // Name: Shivani
    // Team: 5 people

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  12) Virtual destructor ⭐ ->
│      virtual ~Base() = default;      // or  virtual ~Base() { ... }
│
│  ✔ Definition: a virtual destructor makes  delete basePtr  run the
│    destructor of the REAL object (child first, then base).
│  ✔ Destructor bhi ek function hai. Virtual nahi hai to  delete p
│    sirf sticker (Base*) dekhta hai → sirf ~Base() chalta hai.
│
│      WITHOUT virtual ~Base()           WITH virtual ~Base()
│      ─────────────────────────────     ─────────────────────────────
│      delete p;                         delete p;
│        → ~Base()      only             → ~Dog()   (frees bones) ✔
│        ✘ ~Dog() skipped → LEAK,        → ~Base()
│          and undefined behaviour
│
│  ✔ RULE: a class with ANY virtual function → give it a virtual
│    destructor. (g++ -Wall warns "deleting object of polymorphic
│    class type which has non-virtual destructor")
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Animal {
public:
    virtual void sound() { cout << "..." << endl; }
    virtual ~Animal() { cout << "~Animal" << endl; }     // ✔ virtual
};

class Dog : public Animal {
    int* bones;

public:
    Dog() : bones(new int[100]) {}
    void sound() override { cout << "Woof" << endl; }
    ~Dog() override {
        delete[] bones;
        cout << "~Dog (bones freed)" << endl;
    }
};

int main() {

    Animal* a = new Dog();
    a->sound();                          // Woof
    delete a;
    // ~Dog (bones freed)
    // ~Animal

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  13) ⚠ Virtual call inside a constructor / destructor
│  ✔ Objects are built BASE FIRST. While Base() runs, the Derived part
│    doesn't exist yet, and vptr points to BASE's vtable. So a virtual
│    call inside Base() runs the BASE version.
│  ✔ In ~Base() the Derived part is already destroyed → same thing.
│
│      Derived d;
│        Base()     vptr → Base's vtable     whoAmI() → "I am Base"
│        Derived()  vptr → Derived's vtable  (now virtual works)
│
│  ✔ Rule: don't depend on virtual calls in constructors / destructors
│    — call such setup AFTER the object is fully built.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Base {
public:
    Base() {
        cout << "Base ctor -> ";
        whoAmI();                        // Base::whoAmI !
    }

    virtual void whoAmI() { cout << "I am Base" << endl; }

    virtual ~Base() {
        cout << "Base dtor -> ";
        whoAmI();                        // Base version again
    }
};

class Derived : public Base {
public:
    void whoAmI() override { cout << "I am Derived" << endl; }
};

int main() {

    Derived d;                           // Base ctor -> I am Base
    d.whoAmI();                          // I am Derived

    return 0;                            // Base dtor -> I am Base
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  14) ⚠ Default arguments in virtual functions
│  ✔ The function BODY is picked at RUN time (child's), but the DEFAULT
│    VALUE is picked at COMPILE time from the POINTER type (base's).
│  ✔ Result: child's code runs with the BASE's default value — a mix!
│
│      p->print();   body    → OfficePrinter::print   (run time)
│                    copies  → 1  from Printer        (compile time)
│
│  ✔ Rule: don't put default arguments on virtual functions (or keep
│    them exactly the same everywhere).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class Printer {
public:
    virtual void print(int copies = 1) {
        cout << "Printer: " << copies << " copies" << endl;
    }
    virtual ~Printer() = default;
};

class OfficePrinter : public Printer {
public:
    void print(int copies = 10) override {
        cout << "OfficePrinter: " << copies << " copies" << endl;
    }
};

int main() {

    OfficePrinter op;
    op.print();                          // OfficePrinter: 10 copies

    Printer* p = &op;
    p->print();                          // OfficePrinter: 1 copies  ⚠
                                         // child body, BASE default
    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  15) Cost of virtual functions
│  ✔ Memory: +1 hidden vptr per OBJECT (8 bytes), +1 vtable per CLASS
│  ✔ Speed : one extra pointer jump per call, and the compiler usually
│            can't INLINE a virtual call
│  ✔ Most programs: the cost is tiny. Use virtual when you NEED
│    run-time polymorphism — don't make everything virtual "just in case"
│  ✔ When the type is known at compile time → templates / CRTP have
│    zero cost (09_Polymorphism.cpp, 17_ClassTemplates.cpp)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Point {                           // no virtual: small and fast
    float x, y;
    float sum() const { return x + y; }
};

struct VPoint {                          // virtual: extra vptr
    float x, y;
    virtual float sum() const { return x + y; }
    virtual ~VPoint() = default;
};

int main() {

    cout << sizeof(Point) << endl;       // 8
    cout << sizeof(VPoint) << endl;      // 16

    cout << sizeof(Point) * 1000000 / (1024 * 1024) << " MB" << endl;
    // 7 MB    (1 million Points)
    cout << sizeof(VPoint) * 1000000 / (1024 * 1024) << " MB" << endl;
    // 15 MB   (1 million VPoints — double, only because of vptr)

    return 0;
}


/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   WHAT'S NEXT?  →  11_AbstractClass.cpp                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Sometimes the base class has NO sensible body for a function:
 *    what does a generic "Shape" draw? what sound does "Animal" make?
 *  ✔ Then you write  virtual void draw() = 0;  → a PURE virtual function
 *    → the class becomes ABSTRACT. That is the whole next file.
 *
 *        virtual void f();          virtual: body here, child MAY replace
 *        virtual void f() = 0;      pure virtual: no body, child MUST write
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   🎯 INTERVIEW POINTS                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Q1  What is a virtual function?
 *      → A base class function whose call through a base pointer /
 *        reference is decided at run time by the REAL object's type.
 *
 *  Q2  Static vs dynamic binding?
 *      → Static: chosen while compiling, by the pointer / variable type.
 *        Dynamic: chosen while running, by the object (virtual only).
 *
 *  Q3  What are vtable and vptr?
 *      → vtable: one hidden table per class of function addresses.
 *        vptr: one hidden pointer per object, pointing to its class's
 *        vtable; set by the constructor.
 *
 *  Q4  What does run-time polymorphism need?
 *      → Inheritance + virtual function in base + call through a
 *        pointer or reference.
 *
 *  Q5  Why doesn't virtual work on a plain object (by value)?
 *      → Copying a child into a base object slices it — the copy IS a
 *        base object with the base's vptr.
 *
 *  Q6  Can a constructor be virtual? A destructor?
 *      → Constructor: NO (no object or vptr yet). Destructor: YES, and
 *        it MUST be virtual in a base used through pointers.
 *
 *  Q7  What happens if you call a virtual function in a constructor?
 *      → The BASE version runs — the child part isn't built yet.
 *
 *  Q8  Overriding vs hiding?
 *      → Overriding: same signature + base virtual → run-time choice.
 *        Hiding: different signature, or base not virtual → the base
 *        pointer still calls the base version. "override" catches it.
 *
 *  Q9  Why use override?
 *      → The compiler checks the function really overrides something;
 *        typos / wrong const / wrong parameters become errors.
 *
 *  Q10 Cost of virtual?
 *      → One vptr per object, one vtable per class, one extra jump per
 *        call, usually no inlining.
 *
 *  KEY TAKEAWAYS
 *  ────────────────────────────────────────────────────────────────────────────
 *   virtual                 ─► the REAL object decides (at run time)
 *   needs                   ─► inheritance + virtual + pointer / reference
 *   inside                  ─► vptr (per object) → vtable (per class)
 *   always write            ─► override in children
 *   base class destructor   ─► virtual, ALWAYS
 *   traps                   ─► slicing, hiding, ctor call, default args
 */
