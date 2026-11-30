# Chapter 03 · Practical Lab 02 · Evidence
## Game ability virtual console

Student identifier: C00324887

Date (YYYY-MM-DD): 2026-10-31

Visual Studio version: Visual Studio 2026 (18.0)

Platform Toolset: v145 · ISO C++17 · /W4 · Debug / x64

Repository URL, if used: https://github.com/Ian-Ferguson-000/OOProg-C00324887

---

## 01 · Project setup

Project name: labsheet 5 (inside the `labsheet 6` folder)

Check the files you created from scratch:

- [x] `Main.cpp`
- [x] `Abilities.h`
- [x] `Abilities.cpp`
- [x] `Runner.h`
- [x] `Runner.cpp`

- [x] v145 selected
- [x] ISO C++17 selected
- [x] `/W4` selected
- [x] Debug / x64 selected
- [x] The starter program built and printed `Game ability lab`

One project problem I solved, if applicable: none

## 02 · Non-virtual calls

My prediction for the three calls:

- Direct ShieldAbility: ShieldAbility's version — `Shield power: 20`
- GameAbility base reference: GameAbility's own base version of `activate()`, not the shield one
- Direct HealAbility: HealAbility's version — `Healing points: 15`

Actual output:

```text
Direct: Shield power: 20
Base view: [GameAbility base activate() message]
Second type: Healing points: 15
```

Why does the base reference use that function body? Without `virtual`, the call is bound at compile time using the static type of the reference, which is `GameAbility`, so the base function runs even though the object is a `ShieldAbility`.

## 03 · Virtual calls and override

Expected base-reference result: `Base view: Shield power: 20`

Actual base-reference result: `Base view: Shield power: 20`

Which part of this declaration must match the base to make the override valid?

```cpp
void activate() const override;
```

The full signature has to match the base: same name, same (empty) parameter list and the same `const` qualifier.

If you attempted the build-only `const` mismatch: removing `const` from `ShieldAbility::activate()` made the build fail because the function was marked `override` but no longer overrides anything in `GameAbility`.

- [x] The original matching declaration has been restored.

## 04 · Abstract GameAbility

What is the purpose of the following declaration?

```cpp
virtual void activate() const = 0;
```

It makes `activate()` a pure virtual function, so `GameAbility` becomes an abstract interface and every concrete ability has to provide its own `activate()`.

Which of the following may be a complete object? Record the explanation.

- `GameAbility generic{10};` — rejected because `GameAbility` is abstract (it has a pure virtual function), so it can't be created on its own.
- `ShieldAbility shield{20};` — allowed because `ShieldAbility` overrides `activate()`, so it's a concrete class.

- [x] The temporary abstract-object build-only experiment has been removed.
- [x] The remaining valid program builds.

## 05 · Virtual destructor and ownership

Expected destructor messages after the matching `delete`:

```text
- HealAbility
- GameAbility
```

Observed two-line destructor trace:

```text
- HealAbility
- GameAbility
```

Why does the base destructor need to be virtual for this deletion? The object is deleted through a `GameAbility*`, so without a virtual destructor only `~GameAbility()` would run (undefined behaviour) and `~HealAbility()` would be skipped.

Why should you **not** delete a pointer that merely refers to a local `ShieldAbility`? The local object wasn't created with `new` and is destroyed automatically at the end of its scope, so deleting it would be undefined behaviour.

## 06 · Generic runner

Given the three slots `&shield`, `nullptr`, `&heal`:

Predicted number of activations: 2

Actual number: 2

Were shield and heal's stored powers unchanged? yes (20 and 15)

Boundary calls:

| Call | Predicted | Actual |
|---|---|---|
| `activateReady(nullptr, 0)` | 0 | 0 |
| `activateReady(nullptr, 1)` | -1 | -1 |

Why must the runner check a slot for `nullptr` before calling `power()` or `activate()`? Calling a member function through a null pointer is undefined behaviour and would likely crash.

Why can a third concrete ability join the array without a new branch in `Runner.cpp`? The runner only calls the virtual `activate()` through the `GameAbility` interface, so any class that overrides it works automatically.

## Final output

```text
Game ability lab

Virtual calls
Direct: Shield power: 20
Base view: Shield power: 20
Second type: Healing points: 15

Ability runner
Shield power: 20
Healing points: 15
Activated: 2
Powers: 20 15

Boundary checks
Empty: 0
Missing array: -1

Owned action
Healing points: 7
- HealAbility
- GameAbility
Leaving scope
- HealAbility
- GameAbility
- GameAbility
```

Does it match the practical's published final output? yes

If no, record the remaining difference: not applicable

## One real problem I fixed (optional)

What happened? none

What changed? not applicable

What happened after rebuilding? not applicable

## Optional stretch · DashAbility

- [x] Not attempted
- [ ] Attempted: implemented `DashAbility` with `activate() const override`
- [ ] Runner works with DashAbility without edits to `Runner.cpp`

My extra output (if attempted): not attempted

## Final checklist

- [x] My project was created from an Empty Project.
- [x] All five required files are present in the Visual Studio project.
- [x] The program builds with v145, C++17, /W4, Debug / x64.
- [x] The initial non-virtual result has been understood and recorded.
- [x] `activate()` is virtual and then pure in the final base class.
- [x] Both concrete `activate() const` declarations use `override` correctly.
- [x] `GameAbility` cannot be instantiated as a complete object.
- [x] The base destructor is virtual and has a matching definition.
- [x] The owned dynamically allocated `HealAbility` is deleted exactly once.
- [x] The runner skips invalid/null/inactive inputs according to the brief.
- [x] Temporary deliberate compilation failures have been removed.
- [x] The final console output matches the published example.

One concept I can now explain without looking at the code: Dynamic dispatch — when a function is `virtual`, calling it through a base reference or pointer runs the version belonging to the real object type, which is what lets the runner work with any ability without knowing its class.
