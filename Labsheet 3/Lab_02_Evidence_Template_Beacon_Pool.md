# Chapter 2 · Practical Lab 2 · Evidence
## Beacon pool console

Name or student identifier: C00324887

Date (YYYY-MM-DD): 2026-11-26

Repository URL, if used: https://github.com/Ian-Ferguson-000/OOProg-C00324887

Visual Studio version: Visual Studio 2026 (18.0)

Platform Toolset: v145 · Language: C++17 · Configuration: Debug · Platform: x64

---

## 01 · Project setup

**Project name:**

Labsheet3

**Files created:**

- [x] `Main.cpp`
- [x] `Beacon.h`
- [x] `Beacon.cpp`
- [x] `Receiver.h`
- [x] `Receiver.cpp`
- [x] `BeaconPool.h`
- [x] `BeaconPool.cpp`

**Build settings checked:**

- [x] Platform Toolset `v145`
- [x] C++ Language Standard `ISO C++17`
- [x] Warning Level `/W4`
- [x] `Debug`
- [x] `x64`

**First successful console output:**

```text
Beacon pool lab
```

**Did the starter project build and run successfully?**

yes

If no, briefly record the problem you fixed:

not applicable

---

## 02 · Receiver and Beacon

**Why is this enough in `Receiver.h`?**

```cpp
class Beacon;
```

`Receiver.h` only uses `Beacon` through a `const&` parameter, and the compiler doesn't need to know a type's size or members just to declare a reference to it.

**Which files did you include in `Receiver.cpp` before calling `t_beacon.x()`?**

`Receiver.h`, `Beacon.h` (for the full class definition) and `<cstdlib>` (for `std::abs`).

**Prediction before running:**

A receiver at 35 and a beacon at 10 should have range: 25

**Actual output:**

```text
Connection check
Range to beacon: 25
```

**Status:**

complete

---

## 03 · BeaconPool composition

**Why does `BeaconPool.h` need the complete `Beacon` definition rather than only a forward declaration?**

The pool stores `Beacon` objects by value in an array, so the compiler needs to know the full size and layout of `Beacon` to work out the size of `BeaconPool`. A forward declaration doesn't give it that.

**What does this declaration permit?**

```cpp
friend class BeaconPool;
```

It lets `BeaconPool` access `Beacon`'s private members, such as the private default constructor, `activate()` and `reset()`.

**Does friendship itself make `BeaconPool` own a `Beacon`?**

no — friendship only grants access; `BeaconPool` owns beacons because it has the `m_beacons` array as a member (composition).

**Status:**

complete

---

## 04 · Request logic

### Published sequence

**My prediction before running:**

- request 30 -> slot 0
- request 60 -> slot 1
- request 90 -> slot 2
- request 50 when full -> slot -1

**Actual values:**

- request 30 -> slot 0
- request 60 -> slot 1
- request 90 -> slot 2
- request 50 when full -> slot -1

**What range of signal strengths does your `request()` accept?**

1 to 100 inclusive; anything outside that returns -1.

**When should `s_successfulRequests` increase?**

Only when a request is valid and a free slot is actually activated.

**Status:**

complete

---

## 05 · Release and reuse

**Prediction before running:**

- released slot: 1
- released result: true
- strength after release: 0
- reused slot: 1

**Actual result:**

```text
Release and reuse
Released slot 1: true
Strength after release: 0
Request 75 -> slot 1
Active beacons: 3
Successful requests: 4
```

**Why does `reset()` clear the strength as well as the active flag?**

So a released slot doesn't keep showing an old strength value that no longer means anything.

**Why must `release()` validate the index before accessing the array?**

An index outside 0 to `CAPACITY - 1` would access memory outside the array, which is undefined behaviour.

**Status:**

complete

---

## 06 · Per-object state and shared state

**Pool B starts with active count:**

0

**Its first successful request should use slot:**

0

**Should using Pool B change Pool A's active count?**

No

**Expected shared successful-request tally after the Pool B request:**

5

**Actual output:**

```text
Pool B
Pool B active: 0
Pool B request 25 -> slot 0
Pool A active: 3
Pool B active: 1
Successful requests: 5
```

Complete the statements:

`m_beacons` is **per-object** state because each `BeaconPool` object has its own array.

`s_successfulRequests` is **shared (static, class-wide)** state because every `BeaconPool` object refers to the same tally.

---

## 07 · Boundary check

**Prediction:**

- returned slot: -1
- active count afterwards: 0
- should the shared tally increase? no

**Actual result:**

`request(0)` returned -1, active count stayed 0, and the shared tally did not change.

Restore the final `Main.cpp` afterwards. (Restored.)

---

## Final console check

**Paste your final console output below:**

```text
Beacon pool lab

Connection check
Range to beacon: 25

Pool A
Start active: 0
Request 30 -> slot 0
Request 60 -> slot 1
Request 90 -> slot 2
Request 50 -> slot -1
Active beacons: 3
Successful requests: 3

Release and reuse
Released slot 1: true
Strength after release: 0
Request 75 -> slot 1
Active beacons: 3
Successful requests: 4

Pool B
Pool B active: 0
Pool B request 25 -> slot 0
Pool A active: 3
Pool B active: 1
Successful requests: 5
```

**Does it match?**

yes

If no, record the remaining difference:

not applicable

---

## Short understanding check

**1. Why can `Receiver.h` forward-declare `Beacon`?**

Because it only refers to `Beacon` through a reference parameter, which doesn't require the compiler to know the class's size or members.

**2. Why can `BeaconPool.h` not use only the same forward declaration for its array?**

The array holds real `Beacon` objects, so the compiler needs the complete type to know how much space each element takes.

**3. What does `friend class BeaconPool;` grant, and what does it not grant?**

It grants `BeaconPool` access to `Beacon`'s private members. It doesn't create any ownership or relationship between objects, and it doesn't work the other way round.

**4. Why are `poolA` and `poolB` independent even though they use the same class?**

Each object has its own `m_beacons` array, so changing one pool's slots has no effect on the other.

**5. Why can `successfulRequests()` be called using `BeaconPool::successfulRequests()`?**

It's a static member function, so it belongs to the class rather than an object and can be called without one.

---

## One problem I fixed

**What went wrong?**

no problem recorded

**What did I change?**

not applicable

**What happened after rebuilding?**

not applicable

---

## Optional stretch · `full()`

**Did you add `bool full() const;`?**

not attempted

**Actual results:**

not attempted

---

## Final checklist

- [x] I created the solution and project from scratch.
- [x] All seven source/header files are included in the project.
- [x] The project builds with v145, C++17, `/W4`, Debug and x64.
- [x] `Receiver.h` uses a forward declaration of `Beacon`.
- [x] `Receiver.cpp` includes the complete `Beacon` definition before calling Beacon members.
- [x] `BeaconPool.h` includes `Beacon.h` because it stores Beacon objects by value.
- [x] `request()` validates strength, uses the first free slot and returns `-1` when it cannot serve a request.
- [x] `release()` validates the index and resets released state.
- [x] `activeCount()` reports the state of one pool only.
- [x] `successfulRequests()` reports the shared class-wide tally.
- [x] My final console output matches the practical.
- [x] Temporary boundary-check edits have been restored.
- [x] The final project builds successfully.

---

## Final note

One class-relationship concept I can now explain without copying the workbook:

The difference between knowing about a type and containing it: a reference or pointer only needs a forward declaration, but storing an object by value (composition) needs the full class definition because its size becomes part of the containing class.
