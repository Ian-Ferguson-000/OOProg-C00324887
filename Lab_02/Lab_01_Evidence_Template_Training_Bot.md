# Chapter 2 · Practical Lab 1 · Evidence
## Training bot status console

Name or student identifier: C00324887

Date (YYYY-MM-DD): 2026-09-30

Repository URL, if used: https://github.com/Ian-Ferguson-000/OOProg-C00324887

Visual Studio version: Visual Studio 2026 (18.0)

Platform Toolset: v145 · Language: C++17 · Configuration: Debug · Platform: x64

---

## 01 · Project setup

**Project name:**

Labsheet_02

**Files currently in the project:**

- [x] `Main.cpp`
- [x] `TrainingBot.h`
- [x] `TrainingBot.cpp`

**Build settings checked:**

- [x] Platform Toolset `v145`
- [x] C++ Language Standard `ISO C++17`
- [x] Warning Level `/W4`
- [x] `Debug`
- [x] `x64`

**First successful console output:**

```text
Training bot lab
```

**Did the starter project build and run successfully?**

yes

If no, briefly record the problem you fixed:

not applicable

---

## 02 · First class and first object

**Expected health before running:**

100

**Actual console output:**

```text
Training bot lab

First bot
Starting health: 100
```

**Complete this sentence:**

`TrainingBot` is the **class (the type/blueprint)**, while `bot` is an **object (instance)** created from it.

**Why is `m_health` private?**

So that health can only be changed through the class's own functions (like `takeDamage()`), which keep it valid and stop outside code setting it to something like a negative number.

**Status:**

complete

---

## 03 · Challenge 1 — damage

### Normal damage

**My prediction before running:**

Health will be: 75

**Actual health:**

75

### Large damage

**My prediction before running:**

Health will be: 0

**Actual health:**

0

**Why should the result be `0` rather than a negative number?**

Negative health has no meaning for the bot, so `takeDamage()` clamps it at 0 to keep the object in a valid state.

Return the damage amount to `25` before continuing. (Restored.)

**Status:**

complete

---

## 04 · Challenge 2 — `isAlive()`

### After 25 damage

**Expected result:**

```text
Alive: true
```

**Actual result:**

```text
Alive: true
```

### After heavy damage

**Expected result:**

```text
Alive now: false
```

**Actual result:**

```text
Second bot alive: false
```

**Why is `isAlive()` declared with `const`?**

It only reads `m_health` and doesn't change the object, so `const` promises that and lets it be called on const objects.

**Status:**

complete

---

## 05 · Constructors

**Starting health of `firstBot`:**

100

**Starting health of `secondBot`:**

40

**What does this part of the constructor do?**

```cpp
: m_health{t_health}
```

It initialises `m_health` directly with the value passed in when the object is created, before the constructor body runs.

**Status:**

complete

---

## 06 · Challenge 3 — two separate objects

### First run

**My prediction before running:**

- `firstBot` health: 75
- `secondBot` health: 30

**Actual values:**

- `firstBot` health: 75
- `secondBot` health: 30

### Small prediction check

**Prediction:**

- `firstBot` health: 75
- `secondBot` health: 0

**Actual values:**

- `firstBot` health: 75
- `secondBot` health: 0

Restore the damage amount to `10` afterwards. (Restored.)

**What does this experiment show about two objects created from the same class?**

Each object has its own copy of `m_health`, so damaging `secondBot` has no effect on `firstBot`.

**Status:**

complete

---

## 07 · Final program check

**Paste your final console output below:**

```text
Training bot lab

First bot
Starting health: 100
After 25 damage: 75
Alive: true

Second bot
Starting health: 40
After 10 damage: 30
Alive: true

Heavy damage
Second bot health: 0
Second bot alive: false
```

**Does your output match the lab?**

yes

If no, briefly describe the remaining difference:

not applicable

---

## Short understanding check

**1. What is the difference between `TrainingBot` and `firstBot`?**

`TrainingBot` is the class that describes what a bot has and can do, and `firstBot` is one actual object made from that class with its own health value.

**2. Why is `m_health` private?**

So outside code can't change it directly and it can only be modified through member functions that keep it valid.

**3. Why are `health()` and `isAlive()` `const` member functions?**

They only read the object's state and don't modify it, so marking them `const` makes that guaranteed by the compiler.

**4. What does the member initialiser list in `TrainingBot(int t_health)` do?**

It sets `m_health` to the supplied starting health as the object is constructed.

---

## One problem I fixed

**What went wrong?**

no problem recorded

**What did I change?**

not applicable

**What happened after rebuilding?**

not applicable

---

## Optional stretch · `reset()`

**Did you add `reset()`?**

not attempted

**Expected output after reset:**

```text
After reset: 100
```

**Actual output:**

```text
not attempted
```

**What does `reset()` change?**

not attempted

---

## Final checklist

- [x] I created the solution and project from scratch.
- [x] `Main.cpp`, `TrainingBot.h` and `TrainingBot.cpp` are in the project.
- [x] The project builds using C++17, `/W4`, Debug and x64.
- [x] `m_health` is private.
- [x] `takeDamage()` does not allow health to become negative.
- [x] `health()` is `const`.
- [x] `isAlive()` is `const`.
- [x] The default constructor starts a bot at 100 health.
- [x] `TrainingBot(int)` creates a bot with the supplied starting health.
- [x] Two `TrainingBot` objects keep separate health values.
- [x] My final console output matches the published output.
- [x] Any temporary changes used for prediction checks have been restored.
- [x] The final project builds successfully.

---

## Final note

One class concept I can now explain without copying the lab:

Encapsulation: keeping data like `m_health` private and only changing it through member functions means the class can enforce its own rules, like health never going below 0.
