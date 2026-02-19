# Creational Design Patterns - Notes

## 1) What are Creational Patterns?
Creational design patterns focus on object creation logic. They help us avoid hard-coded object construction in client code and make systems easier to extend.

Main goals:
- Encapsulate object creation
- Reduce tight coupling with concrete classes
- Improve readability and maintainability
- Validate object construction when needed

---

## 2) Patterns Covered in This Folder
This folder currently demonstrates:
- `Singleton` in `Creational Pattern/Singleton.cpp`
- `Builder` in `Creational Pattern/builder.cpp`
- `Factory Method` style implementation in `Creational Pattern/FactoryDesign.cpp`

Other common creational patterns (not implemented here):
- Abstract Factory
- Prototype

---

## 3) Singleton Pattern (`Singleton.cpp`)
### Intent
Ensure a class has exactly one instance and provide a global access point.

### Your implementation
Class: `DBConnection`
- Constructor is `private` so outside code cannot create objects directly.
- Copy constructor and assignment operator are deleted.
- `static DBConnection& getInstance()` returns one shared object.
- Uses local static object (`static DBConnection instance;`), which is thread-safe in C++11+.

### Why this is good
- Prevents multiple DB connection manager objects.
- Centralized control for connection-related behavior.

### Output behavior
- `DB Connection Created` appears only once.
- Both `db1` and `db2` point to the same instance.

### Real-life use cases
- Logger
- Configuration manager
- Cache manager
- Database/session manager

### Caution
Singleton introduces global state; excessive use can make testing harder.

---

## 4) Builder Pattern (`builder.cpp`)
### Intent
Construct a complex object step by step, allowing readable and flexible creation.

### Your implementation
Class: `HttpRequest` with nested `HttpRequest::Builder`
- `HttpRequest` constructor is private.
- Builder sets fields using chainable methods:
  - `.url(...)`
  - `.method(...)`
  - `.header(key, value)`
  - `.body(...)`
- `.build()` validates required data (`url`) and throws `runtime_error` if missing.

### Why this is good
- Fluent interface makes object construction clear.
- Handles optional fields naturally.
- Adds validation before object creation completes.

### Real-life use cases
- HTTP requests
- Query builders
- Complex DTO/config object construction

### Caution
For very small objects, Builder can be unnecessary overhead.

---

## 5) Factory Method Pattern (`FactoryDesign.cpp`)
### Intent
Define an interface for creating objects, while subclasses decide which concrete class to instantiate.

### Your implementation
Product hierarchy:
- Abstract product: `Notification`
- Concrete products: `SMSNotification`, `EmailNotification`, `PushNotification`

Creator hierarchy:
- Abstract creator: `NotificationFactory`
- Concrete creators: `SMSFactory`, `EmailFactory`, `PushFactory`

Client code selects a factory (`EmailFactory`) and calls `createNotification()`.

### Why this is good
- Client depends on abstraction (`Notification`), not concrete classes.
- Easy to add new notification types without changing client logic.

### Real-life use cases
- Notification channels
- Document readers by file type
- Payment gateway selection

### Caution
Current implementation uses raw pointers (`new/delete`). In production C++, prefer `std::unique_ptr` to avoid manual memory management mistakes.

---

## 6) Quick Comparison
- `Singleton`: controls instance count (exactly one).
- `Builder`: controls construction steps of one complex object.
- `Factory Method`: controls which concrete type gets created.

Use this decision shortcut:
- Need one shared instance -> Singleton
- Need step-by-step object creation with optional fields -> Builder
- Need to choose one of many concrete implementations -> Factory Method

---

## 7) Improvements You Can Make in This Folder
1. Replace raw pointers in `FactoryDesign.cpp` with `std::unique_ptr`.
2. Add validation in Builder for HTTP method values (`GET`, `POST`, etc.).
3. Add a thread-safe lazy connection simulation in Singleton (if you add stateful resources).
4. Add an `Abstract Factory` example to complete core creational coverage.

---

## 8) Viva/Exam Ready One-Liners
- Singleton: "One class, one instance, global access point."
- Builder: "Separate object construction from representation; build step by step."
- Factory Method: "Defer object creation to subclasses via a common factory interface."

---

## 9) File References
- `Creational Pattern/Singleton.cpp`
- `Creational Pattern/builder.cpp`
- `Creational Pattern/FactoryDesign.cpp`
