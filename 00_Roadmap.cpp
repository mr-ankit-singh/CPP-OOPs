/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     C++ OOP (OBJECT ORIENTED PROGRAMMING)                 ║
 * ║                                  ROADMAP                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is OOP?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ OOP = write a program as a group of OBJECTS
 *  ✔ Object = data (what it HAS) + functions (what it DOES)
 *        Car → data: color, speed      functions: start(), brake()
 *  ✔ Class = the blueprint, Object = the real thing made from it
 *  ✔ 4 pillars:
 *        a. Encapsulation → keep data + functions together, hide data
 *        b. Abstraction   → show only what is needed, hide the "how"
 *        c. Inheritance   → a new class reuses an old class
 *        d. Polymorphism  → same name, different behaviour
 *
 *        ┌─────────────┐     ┌─────────────┐     ┌─────────────┐
 *        │    CLASS    │ ──► │   OBJECT    │ ──► │   MESSAGE   │
 *        │ (blueprint) │     │ (real thing)│     │ (fn call)   │
 *        └─────────────┘     └─────────────┘     └─────────────┘
 *
 *  How to read this roadmap
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Go from top to bottom — each topic needs the ones above it
 *  ✔ (NEW) → topic that was missing in the old roadmap, now added
 *  ✔ ⭐    → very important for interviews
 *  ✔ Which file has which topic → see section 2
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  FULL ROADMAP — TREE                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   C++ OOP
 *   │
 *   ├── 1. INTRODUCTION TO OOP
 *   │   ├── What is OOP
 *   │   ├── Need / Advantages of OOP
 *   │   ├── POP vs OOP  ⭐
 *   │   ├── Key Features of OOP
 *   │   │   ├── Class
 *   │   │   ├── Object
 *   │   │   ├── Abstraction
 *   │   │   ├── Encapsulation
 *   │   │   ├── Inheritance
 *   │   │   ├── Polymorphism
 *   │   │   ├── Message Passing
 *   │   │   └── Dynamic Binding
 *   │   ├── Object & Class Relationship
 *   │   ├── Terms: Data Members, Member Functions, Methods, Messages
 *   │   └── C++ is multi-paradigm (procedural + OOP + generic)  (NEW)
 *   │
 *   ├── 2. CLASS AND OBJECT
 *   │   ├── Defining a Class
 *   │   ├── Creating Objects
 *   │   ├── class vs struct (default public / private)  ⭐  (NEW)
 *   │   ├── Access Specifiers
 *   │   │   ├── public
 *   │   │   ├── private
 *   │   │   └── protected
 *   │   ├── Defining Member Functions
 *   │   │   ├── Inside Class
 *   │   │   └── Outside Class (Scope Resolution ::)
 *   │   ├── Inline Member Functions
 *   │   ├── Nesting of Member Functions
 *   │   ├── Array of Objects
 *   │   ├── Object as Function Argument
 *   │   │   ├── Pass by Value
 *   │   │   ├── Pass by Reference
 *   │   │   ├── Pass by const Reference  (NEW)
 *   │   │   └── Return Object from Function
 *   │   ├── this Pointer  ⭐
 *   │   │   └── return *this → method chaining  (NEW)
 *   │   ├── const Objects and const Member Functions
 *   │   ├── mutable Data Members  (NEW)
 *   │   ├── Getters and Setters  (NEW)
 *   │   ├── Size of an Object (empty class = 1 byte)  ⭐  (NEW)
 *   │   ├── Anonymous / Temporary Objects  (NEW)
 *   │   ├── Nested Class  (NEW)
 *   │   ├── Local Class (class inside a function)  (NEW)
 *   │   ├── Forward Declaration of a Class  (NEW)
 *   │   └── Class in Header (.h) + Source (.cpp) files  (NEW)
 *   │
 *   ├── 3. CONSTRUCTORS AND DESTRUCTORS
 *   │   ├── Introduction
 *   │   ├── Characteristics of Constructors
 *   │   ├── Types of Constructors
 *   │   │   ├── Default Constructor
 *   │   │   ├── Parameterized Constructor
 *   │   │   ├── Copy Constructor  ⭐
 *   │   │   ├── Move Constructor (C++11)  ⭐  (NEW)
 *   │   │   ├── Conversion Constructor (one argument)  (NEW)
 *   │   │   ├── Constructor with Default Arguments
 *   │   │   └── Constructor Overloading
 *   │   ├── Constructor Initialization List  ⭐
 *   │   │   └── Init order = declaration order, not list order  (NEW)
 *   │   ├── In-class Member Initializers (C++11)  (NEW)
 *   │   ├── Delegating Constructor (C++11)  (NEW)
 *   │   ├── = default and = delete  (NEW)
 *   │   ├── explicit Constructor Keyword
 *   │   ├── Uniform / Brace Initialization { }  (NEW)
 *   │   ├── Dynamic Constructor (using new)
 *   │   ├── Destructor
 *   │   ├── Order of Constructor / Destructor Calls
 *   │   ├── Implicit (compiler-made) Copy Constructor
 *   │   ├── Shallow Copy vs Deep Copy  ⭐
 *   │   ├── Copy Assignment vs Move Assignment  (NEW)
 *   │   ├── Rule of 0 / Rule of 3 / Rule of 5  ⭐  (NEW)
 *   │   ├── Copy Elision / RVO (Return Value Optimization)  (NEW)
 *   │   ├── Private Constructor (stop object creation)  (NEW)
 *   │   └── RAII (constructor gets, destructor frees)  ⭐  (NEW)
 *   │
 *   ├── 4. STATIC MEMBERS
 *   │   ├── Static Data Members
 *   │   ├── Static Member Functions
 *   │   ├── Lifetime and Scope of Static Members
 *   │   ├── Initialization of Static Data
 *   │   ├── static const and inline static (C++17)  (NEW)
 *   │   ├── Static local variable inside a member function  (NEW)
 *   │   ├── Counting objects with a static counter  (NEW)
 *   │   └── Static vs Non-Static Members
 *   │
 *   ├── 5. ENCAPSULATION
 *   │   ├── Data Binding (Data + Function together)
 *   │   ├── Data Hiding using Access Modifiers
 *   │   ├── Interfaces for Safe Access
 *   │   ├── Setters with Validation (keep data always correct)  (NEW)
 *   │   ├── const-correctness  (NEW)
 *   │   ├── ⚠ Returning reference to private data breaks it  (NEW)
 *   │   ├── Real-Life Examples (Bank Account, Student Info)
 *   │   └── Benefits (Security, Maintainability)
 *   │
 *   ├── 6. FRIEND CONCEPT
 *   │   ├── Friend Function
 *   │   │   ├── Declaration and Syntax
 *   │   │   ├── Access to Private/Protected Members
 *   │   │   └── Use Cases (Operator Overloading, Two-Class Talk)
 *   │   ├── Friend Member Function of another class  (NEW)
 *   │   ├── Friend Class
 *   │   │   ├── Relationship Between Classes
 *   │   │   └── Advantages and Risks
 *   │   ├── Friendship is NOT inherited / mutual / transitive  (NEW)
 *   │   └── Friend vs Member Function
 *   │
 *   ├── 7. OPERATOR OVERLOADING
 *   │   ├── Need for Operator Overloading
 *   │   ├── Rules & Limitations
 *   │   ├── Operators that CANNOT be overloaded (:: . .* ?:)  ⭐  (NEW)
 *   │   ├── Unary Operators (++, --, -, !)
 *   │   │   └── Prefix ++a vs Postfix a++ (int dummy)  ⭐  (NEW)
 *   │   ├── Binary Operators (+, -, *, /, ==, !=, ...)
 *   │   ├── Overloading Using
 *   │   │   ├── Member Function
 *   │   │   └── Non-Member (Friend) Function
 *   │   ├── Assignment Operator (=)
 *   │   │   └── Self-assignment check + Copy-and-Swap  (NEW)
 *   │   ├── Compound Assignment (+=, -=, ...)  (NEW)
 *   │   ├── Stream Operators (<<, >>)
 *   │   ├── Relational Operators
 *   │   ├── Spaceship <=> and = default comparison (C++20)  (NEW)
 *   │   ├── Subscript Operator [ ]  (NEW)
 *   │   ├── Function Call Operator ( ) → Functor
 *   │   ├── Arrow -> and * (smart-pointer style)  (NEW)
 *   │   ├── Conversion Operator (operator int, operator bool)  (NEW)
 *   │   ├── new / delete Overloading  (NEW)
 *   │   └── Rules for Return Type and Arguments
 *   │
 *   ├── 8. INHERITANCE
 *   │   ├── Concept of Reusability
 *   │   ├── Base Class and Derived Class
 *   │   ├── IS-A vs HAS-A  ⭐  (NEW)
 *   │   ├── Syntax and Access Control
 *   │   │   ├── public Inheritance
 *   │   │   ├── private Inheritance
 *   │   │   ├── protected Inheritance
 *   │   │   └── Access table (what becomes what)  ⭐  (NEW)
 *   │   ├── Types of Inheritance
 *   │   │   ├── Single Inheritance
 *   │   │   ├── Multiple Inheritance
 *   │   │   ├── Multilevel Inheritance
 *   │   │   ├── Hierarchical Inheritance
 *   │   │   └── Hybrid Inheritance
 *   │   ├── Constructor and Destructor in Inheritance
 *   │   │   ├── Order of Execution (Base → Derived)
 *   │   │   ├── Calling Base Constructor with arguments  (NEW)
 *   │   │   └── Inheriting Constructors (using Base::Base)  (NEW)
 *   │   ├── Function Overriding
 *   │   │   └── Calling the Base version (Base::show())  (NEW)
 *   │   ├── Name Hiding + using Base::func  (NEW)
 *   │   ├── Ambiguity in Multiple Inheritance
 *   │   │   ├── Scope Resolution Operator (::)
 *   │   │   └── Virtual Base Class
 *   │   ├── Diamond Problem  ⭐
 *   │   ├── final class / final function (C++11)  (NEW)
 *   │   ├── Upcasting and Downcasting  (NEW)
 *   │   ├── Object Slicing  ⭐  (NEW)
 *   │   └── What is NOT inherited (ctor, dtor, friend, =)  (NEW)
 *   │
 *   ├── 9. POLYMORPHISM
 *   │   ├── Meaning ("Many Forms")
 *   │   ├── Compile-Time Polymorphism (Static Binding)
 *   │   │   ├── Function Overloading
 *   │   │   ├── Operator Overloading
 *   │   │   ├── Constructor Overloading
 *   │   │   └── Templates  (NEW)
 *   │   ├── Runtime Polymorphism (Dynamic Binding)
 *   │   │   ├── Virtual Functions
 *   │   │   ├── Function Overriding
 *   │   │   ├── override keyword (C++11)  ⭐  (NEW)
 *   │   │   ├── Abstract Classes (Pure Virtual Functions)
 *   │   │   ├── Virtual Destructors  ⭐
 *   │   │   └── Dynamic Binding (Late Binding)
 *   │   ├── Static vs Dynamic Binding  ⭐
 *   │   ├── Overloading vs Overriding vs Hiding  ⭐  (NEW)
 *   │   ├── Covariant Return Types  (NEW)
 *   │   ├── Static Polymorphism with CRTP  (NEW)
 *   │   └── std::variant + std::visit (no virtual)  (NEW)
 *   │
 *   ├── 10. VIRTUAL FUNCTIONS
 *   │   ├── Virtual Function Basics (the "sticker vs box" idea)
 *   │   ├── The problem without virtual (static binding)
 *   │   ├── Pointer type vs Object type — who decides?  ⭐  (NEW)
 *   │   ├── Late Binding (decided at run time)
 *   │   ├── vtable and vptr  ⭐
 *   │   ├── override and final (C++11)  ⭐
 *   │   ├── ⚠ Hiding by mistake (signature / const mismatch)
 *   │   ├── ⚠ Object slicing — virtual needs pointer / reference  (NEW)
 *   │   ├── Rules for Virtual Functions
 *   │   ├── Calling the base version inside an override  (NEW)
 *   │   ├── Virtual Destructors  ⭐
 *   │   ├── ⚠ Virtual call inside constructor / destructor
 *   │   ├── ⚠ Default arguments in virtual functions
 *   │   └── Cost of virtual (extra pointer, no inline)
 *   │
 *   ├── 11. ABSTRACT CLASSES AND INTERFACES  (NEW FILE)
 *   │   ├── The problem: a fake body in the base class  (NEW)
 *   │   ├── Pure Virtual Functions ("= 0" means PURE, not "returns 0")  ⭐
 *   │   ├── Abstract Classes (at least one pure virtual left)  ⭐
 *   │   ├── Concrete Class vs Abstract Class  (NEW)
 *   │   ├── What you can / can't do (object ✘, pointer / reference ✔)  ⭐
 *   │   ├── Abstract class WITH constructor, data, normal functions
 *   │   ├── Partly implemented child is STILL abstract  (NEW)
 *   │   ├── Pure Virtual Function WITH a body
 *   │   ├── Pure Virtual Destructor
 *   │   ├── Interface (class with ONLY pure virtual functions)  ⭐
 *   │   ├── Multiple interfaces on one class  (NEW)
 *   │   ├── Template Method (abstract class with fixed steps)  (NEW)
 *   │   ├── Program to an interface (Payment example)  (NEW)
 *   │   ├── ⚠ "pure virtual method called" (call from constructor)  (NEW)
 *   │   ├── Abstract Class vs Interface  ⭐
 *   │   └── Common myths about abstract classes  (NEW)
 *   │
 *   ├── 12. ABSTRACTION
 *   │   ├── Concept of Abstraction (show WHAT, hide HOW)
 *   │   ├── Hiding Implementation Details
 *   │   ├── Showing Only Essential Features
 *   │   ├── Abstraction via abstract class / interface (recap of 11)
 *   │   ├── Abstraction using header files
 *   │   └── Abstraction vs Encapsulation  ⭐
 *   │
 *   ├── 13. TYPE CASTING IN OOP
 *   │   ├── static_cast
 *   │   ├── dynamic_cast  ⭐
 *   │   │   └── nullptr (pointer) / bad_cast (reference)  (NEW)
 *   │   ├── const_cast
 *   │   ├── reinterpret_cast
 *   │   ├── RTTI: typeid and type_info  (NEW)
 *   │   └── User-defined Conversions (ctor + operator)  (NEW)
 *   │
 *   ├── 14. RELATIONSHIPS BETWEEN CLASSES
 *   │   ├── Association
 *   │   ├── Aggregation (weak HAS-A)
 *   │   ├── Composition (strong HAS-A)  ⭐
 *   │   ├── Dependency (USES-A)
 *   │   ├── Multiplicity (1-1, 1-many, many-many)  (NEW)
 *   │   ├── Composition over Inheritance  ⭐  (NEW)
 *   │   └── Real-Life Implementation Examples
 *   │
 *   ├── 15. EXCEPTION HANDLING WITH CLASSES  (NEW)
 *   │   ├── Custom Exception Class (derive from std::exception)
 *   │   ├── Override what()
 *   │   ├── Exception Hierarchy + catch order (child first)
 *   │   ├── Catch by const reference (avoid slicing)  ⭐
 *   │   ├── Exception thrown in a Constructor
 *   │   ├── ⚠ Never throw from a Destructor
 *   │   ├── noexcept (and why move ctor should be noexcept)
 *   │   └── Stack Unwinding + RAII
 *   │
 *   ├── 16. OBJECT LIFETIME AND MEMORY  (NEW)
 *   │   ├── Objects on Stack vs Heap
 *   │   ├── new / delete with Objects
 *   │   ├── new[] / delete[] for Array of Objects
 *   │   ├── Placement new
 *   │   ├── Smart Pointers with Classes
 *   │   │   ├── unique_ptr (single owner)
 *   │   │   ├── shared_ptr (many owners)
 *   │   │   ├── weak_ptr (break cyclic reference)
 *   │   │   └── unique_ptr<Base> for polymorphism  ⭐
 *   │   ├── Object Memory Layout (padding, vptr)
 *   │   ├── Lifetime of Temporary Objects
 *   │   └── ⚠ Dangling Pointers / References to objects
 *   │
 *   ├── 17. TEMPLATES WITH OOP (GENERIC CLASSES)  (NEW)
 *   │   ├── Class Template
 *   │   ├── Member Function Template
 *   │   ├── Template Specialization (full / partial)
 *   │   ├── Class Template + Inheritance
 *   │   ├── CRTP (Curiously Recurring Template Pattern)
 *   │   └── Templates vs Virtual Functions (when to use which)
 *   │
 *   ├── 18. DESIGN PRINCIPLES  (NEW)
 *   │   ├── SOLID  ⭐
 *   │   │   ├── S → Single Responsibility
 *   │   │   ├── O → Open / Closed
 *   │   │   ├── L → Liskov Substitution
 *   │   │   ├── I → Interface Segregation
 *   │   │   └── D → Dependency Inversion
 *   │   ├── DRY, KISS, YAGNI
 *   │   ├── Composition over Inheritance
 *   │   └── Law of Demeter (talk only to close friends)
 *   │
 *   ├── 19. DESIGN PATTERNS & IDIOMS (BASIC)  (NEW)
 *   │   ├── Creational
 *   │   │   ├── Singleton  ⭐
 *   │   │   ├── Factory  ⭐
 *   │   │   ├── Builder
 *   │   │   └── Prototype (virtual clone())
 *   │   ├── Structural
 *   │   │   ├── Adapter
 *   │   │   ├── Decorator
 *   │   │   └── Facade
 *   │   ├── Behavioral
 *   │   │   ├── Observer  ⭐
 *   │   │   ├── Strategy  ⭐
 *   │   │   └── Command
 *   │   └── C++ Idioms
 *   │       ├── RAII
 *   │       ├── PIMPL (pointer to implementation)
 *   │       ├── Copy-and-Swap
 *   │       └── NVI (Non-Virtual Interface)
 *   │
 *   └── 20. PRACTICAL IMPLEMENTATION / DESIGN
 *       ├── Applying All Four OOP Pillars Together
 *       ├── UML Class Diagrams (Basic Understanding)
 *       ├── Modular OOP Design
 *       ├── Example Mini Projects
 *       │   ├── Student Management System
 *       │   ├── Banking System
 *       │   ├── Employee Record System
 *       │   ├── Shape / Geometry Hierarchy
 *       │   ├── Library Management System  (NEW)
 *       │   └── Parking Lot (LLD interview favourite)  (NEW)
 *       ├── Common OOP Mistakes  (NEW)
 *       └── Best OOP Practices in C++
 *
 *  ✔ The old roadmap had some topics twice ("Virtual Base Class" in 6,
 *    "Static Members" in 2 and 11). They are now listed ONCE only.
 *  ✔ Order (2026-12): Static Members moved up next to Class basics;
 *    Friend + Operator Overloading come before Inheritance;
 *    Virtual (10) → Abstract Class (11) → Abstraction (12) come AFTER
 *    Inheritance + Polymorphism, because "= 0" needs "virtual" first.
 *  ✔ Practical Implementation stays at the end (20).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  FILES IN THIS FOLDER                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ One file = one roadmap section, same number (file 06 = section 6)
 *  ✔ Every topic in the tree above has its own block in that file
 *  ✔ Each block = one complete program → select it, Ctrl + Alt + N
 *  ────────────────────────────────────────────────────────────────────────────
 *   01_Introduction.cpp              ─► 1.  Introduction to OOP
 *   02_ClassObject.cpp               ─► 2.  Class and Object
 *   03_Constructors.cpp              ─► 3.  Constructors and Destructors
 *   04_StaticMembers.cpp             ─► 4.  Static Members
 *   05_Encapsulation.cpp             ─► 5.  Encapsulation
 *   06_FriendFunction.cpp            ─► 6.  Friend Concept
 *   07_OperatorOverloading.cpp       ─► 7.  Operator Overloading
 *   08_Inheritance.cpp               ─► 8.  Inheritance
 *   09_Polymorphism.cpp              ─► 9.  Polymorphism (overview)
 *   10_VirtualFunction.cpp           ─► 10. Virtual Functions
 *   11_AbstractClass.cpp             ─► 11. Abstract Classes & Interfaces
 *   12_Abstraction.cpp               ─► 12. Abstraction
 *   13_TypeCasting.cpp               ─► 13. Type Casting in OOP
 *   14_ClassRelationships.cpp        ─► 14. Relationships Between Classes
 *   15_ExceptionsWithClasses.cpp     ─► 15. Exception Handling with Classes
 *   16_ObjectLifetimeMemory.cpp      ─► 16. Object Lifetime and Memory
 *   17_ClassTemplates.cpp            ─► 17. Templates with OOP
 *   18_DesignPrinciples.cpp          ─► 18. Design Principles (SOLID)
 *   19_DesignPatterns.cpp            ─► 19. Design Patterns & Idioms
 *   20_MiniProjects.cpp              ─► 20. Practical Implementation
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  🚨 MUST KNOW FOR INTERVIEWS  ⭐⭐⭐                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   4 pillars   class vs struct   this pointer   empty class size
 *   copy constructor   shallow vs deep copy   Rule of 3 / 5   RAII
 *   initialization list   explicit   virtual function   vtable / vptr
 *   virtual destructor   pure virtual   abstract class vs interface
 *   overloading vs overriding   static vs dynamic binding
 *   diamond problem   virtual base class   object slicing
 *   access table in inheritance   friend function   prefix vs postfix ++
 *   dynamic_cast   composition vs inheritance   SOLID   Singleton
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  QUICK TABLES                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Access after inheritance
 *  ────────────────────────────────────────────────────────────────────────────
 *   BASE MEMBER     public INHERIT   protected INHERIT   private INHERIT
 *   ─────────────   ──────────────   ─────────────────   ───────────────
 *   public          public           protected           private
 *   protected       protected        protected           private
 *   private         NOT accessible   NOT accessible      NOT accessible
 *
 *  Special member functions (compiler can make these for you)
 *  ────────────────────────────────────────────────────────────────────────────
 *   Default constructor      A()
 *   Destructor               ~A()
 *   Copy constructor         A(const A&)
 *   Copy assignment          A& operator=(const A&)
 *   Move constructor         A(A&&) noexcept
 *   Move assignment          A& operator=(A&&) noexcept
 *
 *  ⚠ If you write ONE of destructor / copy / move yourself,
 *    you usually need to write ALL of them (Rule of 5).
 */
