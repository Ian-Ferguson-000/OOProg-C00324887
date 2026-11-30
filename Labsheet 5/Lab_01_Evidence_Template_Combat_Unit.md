# Chapter 3 · Practical Lab 1 · Evidence
## Combat unit inheritance console

Name or student identifier: C00324887

Date (YYYY-MM-DD): 2026-11-26

Repository URL, if used: https://github.com/Ian-Ferguson-000/OOProg-C00324887

Visual Studio version: Visual Studio 2026 (18.0)

Platform Toolset: **v145** · Language: **C++17** · Build: **Debug / x64** · Warning level: **/W4**

---

## 01 · Project created from scratch

**Project and solution name:** Labsheet_5

Files present:

- [x] `Main.cpp`
- [x] `CombatUnit.h`
- [x] `CombatUnit.cpp`
- [x] `Archer.h`
- [x] `Archer.cpp`

- [x] I selected v145, ISO C++17, `/W4`, and Debug/x64.
- [x] The first program built and printed `Combat unit inheritance lab`.

**If the first build needed a repair, what did you fix?**

no repair required

## 02 · CombatUnit base

What health did you give the first CombatUnit? 60

What did `attackPower()` return? 0

**Predict before running:** what should happen when the inner block ends?

`guard` goes out of scope, so its destructor runs and prints `- CombatUnit`.

**What actually appeared in your console?**

```text
Base unit
+ CombatUnit
Health: 60
Attack: 0
- CombatUnit
```

**Why is `m_health` private rather than directly editable from `main()`?**

So health can only be read through `health()` and can't be changed to an invalid value from outside the class.

## 03 · Archer inheritance

**Predict before running:** write the order of the two constructor messages and the two destructor messages.

```text
+ CombatUnit
+ Archer
- Archer
- CombatUnit
```

**Actual order:**

```text
+ CombatUnit
+ Archer
- Archer
- CombatUnit
```

**Starting health:** 80

**Archer attack power:** 12

**Why must the Archer constructor initialise `CombatUnit{t_health}` before its own body runs?**

The base part of an Archer is built first, and `CombatUnit` has no default constructor, so the Archer has to pass the health to it in the initialiser list. `m_health` is private, so Archer couldn't set it in its body anyway.

**Can Archer directly access CombatUnit’s private `m_health`? Why?**

No — private members are only accessible inside `CombatUnit` itself; Archer has to use the public `health()` function.

## 04 · Copy or view?

| Expression | Prediction | Observed |
|---|---|---|
| `archer.attackPower()` | 12 | 12 |
| `baseCopy.attackPower()` | 0 | 0 |
| `baseView.attackPower()` | 0 | 0 |
| `pBase->attackPower()` | 0 | 0 |
| `archer.attackPower()` again | 12 | 12 |

**Which declaration makes a new independent base object?**

`CombatUnit baseCopy{archer};`

**Which declarations are only views of the original Archer?**

`CombatUnit const& baseView{archer};` and `CombatUnit const* pBase{&archer};`

**Why does a base reference produce the base attack result even though it still refers to the Archer?**

`attackPower()` isn't virtual, so the call is decided at compile time by the static type of the reference (`CombatUnit`), which picks `CombatUnit::attackPower()`.

**Why does the copied CombatUnit produce a destructor message without printing another parameterised constructor message?**

`baseCopy` is made by the compiler-generated copy constructor, which doesn't print anything, but it's still a real object so its destructor prints `- CombatUnit` when it goes out of scope.

## 05 · Known-object conversion

Identify the complete object that `pUnit` points into: the local `Archer archer{75, 9}`

**Expected base health:** 75

**Expected recovered Archer attack:** 9

**Observed values:** Base health: 75, Recovered attack: 9

**What fact makes this particular `static_cast<Archer*>` valid?**

`pUnit` is known to point at the `CombatUnit` part of a real `Archer` object, so casting back down to `Archer*` gives a valid pointer.

**Should either pointer be deleted in this lab? Explain briefly.**

No — they both point at a local stack object that wasn't created with `new`, so it is destroyed automatically at the end of the block.

## 06 · Access investigation

**Before changing the inheritance keyword, predict which access rule will change.**

With `protected` inheritance, `CombatUnit`'s public members become protected in `Archer`, so `main()` can't call `archer.health()` or convert an `Archer` to a `CombatUnit` reference/pointer.

**Did you temporarily try `protected` inheritance?** yes

**If attempted, what did the compiler reject?**

The calls to `archer.health()` from `main()` (inaccessible) and the conversions from `Archer` to `CombatUnit` for `baseCopy`, `baseView` and `pBase` (inaccessible base).

- [x] I restored `class Archer : public CombatUnit`.
- [x] The restored project builds successfully.

## Final console check

- [x] All four sections match the expected output published in the lab.
- [x] The program reports attack `12` directly, and `0` through the copied/base views.
- [x] A known-object cast reports base health `75` and recovered attack `9`.
- [x] The constructor/destructor messages appear in the expected order.
- [x] I have removed any temporary build-only faults.

**Remaining difference from the published output, if any:**

none

Final output:

```text
Combat unit inheritance lab

Base unit
+ CombatUnit
Health: 60
Attack: 0
- CombatUnit

Archer unit
+ CombatUnit
+ Archer
Health: 80
Attack: 12
- Archer
- CombatUnit

Copy and views
+ CombatUnit
+ Archer
Direct attack: 12
Copied attack: 0
Reference attack: 0
Pointer attack: 0
Original attack: 12
- CombatUnit
- Archer
- CombatUnit

Known-object cast
+ CombatUnit
+ Archer
Base health: 75
Recovered attack: 9
- Archer
- CombatUnit
```

## One problem I fixed (only if applicable)

**What happened?** no issue encountered

**What did I change?** not applicable

**What happened after rebuilding?** not applicable

## Optional stretch · VeteranArcher

**Attempted?** no

**Predicted attack for arrow power 12 and bonus 3:** not attempted

**Observed:** not attempted

**Why did you write `Archer::attackPower()` inside the third-level function?**

not attempted

## Final reflection

Inheritance means an `Archer` *is a* `CombatUnit` with extra parts; slicing happens when you copy an Archer into a plain `CombatUnit`, which makes a new base-only object and loses the Archer parts; viewing through a base reference or pointer doesn't copy anything — it's still the same Archer, just seen through the base type.
