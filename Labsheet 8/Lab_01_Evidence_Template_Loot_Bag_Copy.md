# Chapters 4–5 · Practical Lab 01 · Evidence
## Loot bag copy console

Student identifier: C00324887

Date (YYYY-MM-DD): 2026-11-26

Visual Studio version: Visual Studio 2026 (18.0)

Repository link (if used): https://github.com/Ian-Ferguson-000/OOProg-C00324887

**Build:** v145 · C++17 · /W4 · /EHsc · Debug · x64

---

## 01 · Project created from scratch

- [x] `Main.cpp` is included in the project.
- [x] `LootBag.h` is included in the project.
- [x] `LootBag.cpp` is included in the project.
- [x] The project builds and prints `Loot bag copy lab`.
- [x] I checked the required v145/C++17/Debug/x64 settings.

If the first build failed, what did you fix? not applicable

## 02 · One owning bag

For `LootBag bag{3}`, predict the starting values before running:

- Slot count: 3
- Slot 0: 10
- Slot 2: 30
- Slot 1 after `setSlot(1, 45)`: 45

Observed **Basic bag** output:

```text
Basic bag
Count: 3
First: 10
Last: 30
Middle changed: true
Middle: 45
```

Why does the destructor use `delete[]` instead of `delete`? The slots were allocated with `new int[...]`, and array `new[]` has to be released with `delete[]`.

What does `data()` return, and who releases that storage? It returns a read-only borrowed pointer to the bag's internal array. The bag still owns it and its destructor releases it; the caller must never delete it.

## 03 · Shallow-copy thought experiment (do not execute)

- After the hypothetical assignment, what array does `left` point to? Y
- What array does `right` point to? Y
- What happened to X? Nothing points to it any more, so it is leaked.
- Why could destruction later be unsafe? Both bags think they own Y, so both destructors would call `delete[]` on the same array — a double delete, which is undefined behaviour. Changes through one bag would also show up in the other.

Why is a borrowed pointer different from a second owner? A borrowed pointer only looks at the memory and never releases it, while an owner is responsible for deleting it, so there must only be one owner.

## 04 · Deep-copy assignment

- Source slot 0: 77
- Target slot 0: 9
- Do the two live, non-empty `data()` pointers differ? yes

Actual output:

```text
Deep assignment
Source: 77
Target: 9
Independent storage: true
```

1. **Check:** if `this == &t_other`, return `*this` straight away (self-assignment).
2. **Prepare:** allocate a new array (`replacement`) sized for the source, or `nullptr` if the source is empty.
3. **Copy:** copy the source's values into `replacement` with `std::copy_n`.
4. **Commit:** `delete[]` the old array, then set `m_slots = replacement` and `m_slotCount` to the source count, and `return *this`.

Why is the old destination allocation kept alive during preparation? If `new[]` throws, the destination still has its original valid array, so the object isn't left broken.

## 05 · Self-assignment

- Predicted target slot 0: 9
- Actual target slot 0: 9

What are the expressions used to identify self-assignment? `this == &t_other` — comparing the address of the current object with the address of the source.

## 06 · Copy construction

In `LootBag copied = source;`, is the destination being **created** or **assigned to**? created

- Original: 20
- Copy: 5
- Independent storage check: true

Actual output:

```text
Copy construction
Source middle: 20
Copy middle: 5
Independent storage: true
```

Why does the copy constructor not release an old destination array? The object is brand new, so it has no old array yet — there's nothing to release.

## 07 · Chaining and a copied function parameter

For `a = b = c;`, which assignment is evaluated first? `b = c` (assignment groups right-to-left: `a = (b = c)`)

- a slot 0: 88
- b slot 0: 88
- c slot 0: 88
- All three independent: true

For `previewFirst(LootBag t_bag)`:

- The returned preview value is: 99
- The caller's unchanged original value is: 7
- Why do the values differ? The parameter is passed by value, so the function changes its own copy-constructed bag, not the caller's.

## 08 · Final console output

```text
Loot bag copy lab

Basic bag
Count: 3
First: 10
Last: 30
Middle changed: true
Middle: 45

Deep assignment
Source: 77
Target: 9
Independent storage: true

Self-assignment
Target still: 9

Copy construction
Source middle: 20
Copy middle: 5
Independent storage: true

Chained assignment
A first: 88
B first: 88
C first: 88
All independent: true

Empty bag
Count: 0
No allocation: true

By-value preview
Preview: 99
Original: 7
```

Does your output match the published lab transcript? yes

If no, record what still differs: not applicable

## Short understanding check

**1.** Why does copying an owning raw pointer's address not count as a deep copy?

Both objects would then point to the same array, so there's still only one set of data with two owners; a deep copy needs a new array with the values copied into it.

**2.** What distinguishes a copy constructor from a copy assignment operator?

The copy constructor creates a new object from an existing one, while copy assignment replaces the contents of an object that already exists, so it has to deal with self-assignment and release the old data.

**3.** What does `return *this;` return in the assignment function?

A reference to the object that was just assigned to, which is what allows chaining like `a = b = c`.

**4.** Why might a `std::vector<int>` remove the need for a handwritten destructor and copy operations in a new class?

`std::vector` already manages its own memory and deep-copies correctly, so the compiler-generated destructor and copy operations would just work (rule of zero).

## One problem I fixed (only if applicable)

What went wrong? no problem recorded

What did you change? not applicable

What happened after rebuilding? not applicable

## Optional stretch — `resize()`

Only if attempted: not attempted

## Final checklist

- [x] The project was created from scratch with the expected three C++ files.
- [x] I can explain the owner and the borrowed `data()` pointer.
- [x] Copying was disabled until the safe functions were in place.
- [x] The destructor uses `delete[]`.
- [x] Assignment handles self-assignment and prepares before committing.
- [x] The copy constructor allocates independent storage for a non-empty source.
- [x] I can distinguish copy construction, assignment and a by-value parameter.
- [x] Chained assignment works.
- [x] The empty bag has zero slots and no allocation.
- [x] My final console output matches the published output.
- [x] I restored temporary edits and saved my working project.

One ownership rule I can now explain without copying the brief: A class that owns raw memory needs a destructor, copy constructor and copy assignment (rule of three) so that every copy gets its own storage and each allocation is deleted exactly once.
