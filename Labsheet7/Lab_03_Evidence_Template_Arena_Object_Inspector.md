# Chapter 03 – Practical Lab 03 – Evidence
## Arena Object Inspector

**Student ID:** C00324887  
**Date (YYYY-MM-DD):** 2026-11-12  
**Visual Studio version:** Visual Studio 2026 (18.0)  
**Repository link (if used):** https://github.com/Ian-Ferguson-000/OOProg-C00324887

Build settings: v145 · C++17 · `/W4` · `/GR` · `/EHsc` · Debug · x64

---

## 01 · Project setup

- [ ] Created an Empty Project named `ArenaObjectInspectorLab`.
- [x] Added `Main.cpp`, `ArenaObjects.h`, `ArenaObjects.cpp`, `Inspector.h` and `Inspector.cpp`.
- [x] Selected C++17, `/W4`, `/GR`, `/EHsc`, Debug and x64.
- [x] The starting project built and printed `Arena object inspector`.

**If a build problem occurred, what did you fix?**  
no problem recorded

## 02 · Shared virtual behaviour

**Which class is abstract, and why?**  
`ArenaObject`, because `report()` is declared pure virtual (`= 0`).

**What does `EliteGuard` inherit from `Guard`?**  
It inherits `Guard`'s health member and `health()` function (and through `Guard`, the `ArenaObject` interface), then adds its own bonus and its own `report()` override.

**Shared behaviour output:**

```text
Shared behaviour
Guard health: 60
Elite guard health: 90, bonus: 15
Supply crate items: 4
```

**Why can `selected->report()` call the correct function for all three objects?**  
`report()` is virtual, so the call is dispatched at runtime to the version for the actual object `selected` points to.

## 03 · Checked Guard views

| Argument | My prediction | Actual |
|---|---|---|
| `&guard` | 60 | 60 |
| `&elite` | 90 | 90 |
| `&crate` | -1 | -1 |
| `nullptr` | -1 | -1 |

**Why must the cast result be checked before calling `health()`?**  
`dynamic_cast` returns `nullptr` when the object isn't a Guard (or the input is null), and calling `health()` through a null pointer is undefined behaviour.

**Does a successful cast create a new Guard object or owner?**  
No — it just gives a `Guard const*` view of the same existing object; nothing is copied and ownership doesn't change.

## 04 · Exact types

**Record the five exact-type checks shown in the lab:**

```text
Exact type checks
Guard is exact Guard: true
Elite is exact Guard: false
Elite is exact EliteGuard: true
Crate is exact Guard: false
Pointer is ArenaObject const*: true
```

**Why is `EliteGuard` Guard-compatible but not exactly `Guard`?**  
`EliteGuard` derives from `Guard`, so `dynamic_cast<Guard const*>` succeeds, but its runtime type is `EliteGuard`, so `typeid` doesn't equal `typeid(Guard)`.

**How do `typeid(selected)` and `typeid(*selected)` differ?**  
`typeid(selected)` gives the static type of the pointer variable (`ArenaObject const*`), while `typeid(*selected)` gives the dynamic type of the object it points at (e.g. `EliteGuard`).

## 05 · Checked references

**Record the two reference-cast results:**

```text
Reference casts
Guard reference: 60
Crate reference: not a Guard
```

**What does a failed checked `Guard const&` conversion do, and which exception is caught?**  
Since a reference can't be null, a failed `dynamic_cast` to `Guard const&` throws, and `main()` catches it as `std::bad_cast`.

## 06 · Mixed selection

**Predictions (before running):**

- Guard-compatible objects: 2
- Exact Guard objects: 1
- Empty selection result: 0
- Positive count with null array result: -1

**Actual output:**

```text
Selection
Guard-compatible: 2
Exact guards: 1
Empty selection: 0
Missing storage: -1
```

**Which checks run before indexing the selection array?**  
The count is checked to be within 0–4 (otherwise -1), a count of 0 returns 0 straight away, and then a null array pointer returns -1 — all before any `t_objects[index]` access.

**Why is a null-element guard required before `typeid(*slot)`?**  
Dereferencing a null pointer inside `typeid` throws `std::bad_typeid`, so empty slots have to be skipped first.

## 07 · Virtual function definition investigation

**Was the temporary error observed during compilation or linking?**  
Linking

**What definition was missing?**  
The body of `SupplyCrate::report()` — without it the class's vtable couldn't be generated, so the linker reported an unresolved external symbol.

**What did you restore to fix the build?**  
I put the `SupplyCrate::report() const` definition back in `ArenaObjects.cpp` and rebuilt.

## 08 · Final console output

```text
Arena object inspector

Shared behaviour
Guard health: 60
Elite guard health: 90, bonus: 15
Supply crate items: 4

Checked guard views
Guard: 60
Elite guard: 90
Crate: -1
None: -1

Exact type checks
Guard is exact Guard: true
Elite is exact Guard: false
Elite is exact EliteGuard: true
Crate is exact Guard: false
Pointer is ArenaObject const*: true

Reference casts
Guard reference: 60
Crate reference: not a Guard

Selection
Guard-compatible: 2
Exact guards: 1
Empty selection: 0
Missing storage: -1
```

- [x] The output matches the practical's final expected result.
- [x] The temporary missing-definition experiment has been reversed.
- [x] The final Debug/x64 project builds successfully.

**One key difference between a compatible derived view and exact runtime type:**  
`dynamic_cast` asks "can this object be used as a Guard?", which is true for Guard and anything derived from it, while `typeid` asks "is this object exactly a Guard?", which is only true for a plain Guard.

## Optional stretch · Object size

not attempted

---

### Final checklist

- [x] I wrote and understood the class definitions and member-function bodies.
- [x] I used `dynamic_cast` with safe failure handling.
- [x] I compared exact runtime types using `typeid`, not class-name strings.
- [x] I handled a failed reference cast using `std::bad_cast`.
- [x] I validated the selection count and skipped null slots.
- [x] I fixed and documented the missing virtual function definition.
- [x] I restored the final program and obtained the expected output.
