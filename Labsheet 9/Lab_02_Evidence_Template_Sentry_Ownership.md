# Sentry ownership and cache console evidence

**Chapters 4–5 · Practical lab 02**

Name or student identifier: C00324887  
Date (YYYY-MM-DD): 2026-12-01  
Visual Studio version: Visual Studio 2026 (18.0)  
Project or repository location: `Labsheet 9/SmartSentryLab` in https://github.com/Ian-Ferguson-000/OOProg-C00324887

## 01 Set up SmartSentryLab

Project name: SmartSentryLab

- [x] `Main.cpp`
- [x] `Bot.h`
- [x] `Bot.cpp`
- [x] `Score.h`
- [x] `Score.cpp`
- [x] v145, C++17, `/W4`, `/EHsc`, precompiled headers disabled, Debug / x64

Did the first build succeed? Yes  
If you had to fix something, what changed? Nothing needed fixing.

Actual first console output:

```text
Sentry ownership lab
```

## 02 Define a bot and trace its lifetime

Predict the three Bot 5 lines that should follow the lab heading.

```text
+ Bot 5
Bot ID: 5
- Bot 5
```

Actual three lines:

```text
+ Bot 5
Bot ID: 5
- Bot 5
```

What triggers the destructor for the local `bot`? The closing brace of the inner block it was declared in — `bot` goes out of scope there, so `~Bot()` runs automatically.  
Did you remove the temporary block before Stage 03? Yes

## 03 Move a unique owner

Predict before running:

- Will `first` be empty after the move? Yes — moving a `unique_ptr` leaves the source as `nullptr`.
- Does `second.get()` still give the address saved in `borrowed`? Yes — only the owner moved, not the bot.
- What will `squad[0]->id()` report? 7
- Which operation destroys Bot 7? `squad.clear()`
- How many construction and destruction messages will appear? One of each (`+ Bot 7` and `- Bot 7`), since the bot itself is never copied or moved.

Actual output for `Exclusive ownership`:

```text
Exclusive ownership
+ Bot 7
First empty: true
Same bot: true
Squad bot: 7
- Bot 7
```

| Checkpoint | Which handle owns Bot 7? | Can the borrowed address still be used? |
|---|---|---|
| Factory result assigned to first | `first` | Yes |
| Owner moved into second | `second` (`first` is now empty) | Yes |
| Owner moved into squad | `squad[0]` (`second` is now empty) | Yes |
| Vector cleared | Nobody — Bot 7 has been destroyed | No |

Why does the borrowed pointer carry no ownership? It's just a raw `Bot*` copied from `get()`; it isn't a smart pointer, so it isn't counted as an owner and doesn't delete or keep anything alive.  
Which operation makes its old address unusable, and why? `squad.clear()` — it destroys the last `unique_ptr` owner, which deletes Bot 7, so the address now points to freed memory. That's why `borrowed` is set to `nullptr` straight after and never used again.

## 04 Share a bot with the HUD

Predict the strong owner count after making `hud` and after resetting `world`. Also predict which reset prints the destructor line.

Prediction: 2 owners after `hud` is made, 1 after `world.reset()`. `hud.reset()` prints `- Bot 20` because it drops the last owner.

Actual output for `Shared ownership`:

```text
Shared ownership
+ Bot 20
Owners after HUD: 2
Owners after reset: 1
HUD bot: 20
- Bot 20
```

Why does Bot 20 survive `world.reset()`? What ends its lifetime? `hud` was copied from `world`, so they share one ownership group. Resetting `world` only drops the count from 2 to 1, and `hud` is still a strong owner. `hud.reset()` drops the count to 0, which destroys Bot 20.  
On paper, what would go wrong if another independent `shared_ptr<Bot>` were constructed from `world.get()`? A raw address doesn't carry the existing control block, so the new `shared_ptr` would start a second, separate ownership group with its own count of 1. Each group would think it owns Bot 20, so when both counts hit 0 the bot would be deleted twice (undefined behaviour), and one group could also delete it while the other was still using it.

## 05 Observe a partner with a weak pointer

Predict the IDs that Bot 31 reports before and after the last strong owner of Bot 32 resets. Does the weak link keep Bot 32 alive?

Prediction: 32 before the reset and -1 after. No — a `weak_ptr` doesn't count as an owner, so Bot 32 is destroyed as soon as `second.reset()` runs.

Actual output for `Weak partner`:

```text
Weak partner
+ Bot 31
+ Bot 32
Partner before reset: 32
- Bot 32
Partner after reset: -1
- Bot 31
```

What does `lock()` return after Bot 32 is destroyed? An empty `shared_ptr` (null), so `partnerId()` returns -1.  
On paper, why would two strong partner links keep both bots alive? If each bot held a `shared_ptr` to the other, then after `first` and `second` were reset each bot would still have a use count of 1 from its partner. Neither count could reach 0, so neither destructor would run — a reference cycle that leaks both bots.

## 06 Cache a total within one call

Predict the scores and helper calls with weights `{2, 4, 6}` and four samples. First add the weights once. Use that total for each sample to predict the score, then count how many times each version calls the helper.

The weight total is 2 + 4 + 6 = 12, so four samples gives 12 × 4 = 48.

| Prediction | Repeated version | Cached version |
|---|---|---|
| Final score | 48 | 48 |
| Helper calls | 4 | 1 |

Actual output for `Cache check`:

```text
Cache check
Repeated score: 48
Cached score: 48
Repeated calls: 4
Cached calls: 1
Same result: true
```

| Input | Expected repeated score / calls | Expected cached score / calls | Observed repeated score / calls | Observed cached score / calls | Pass / fail / not run |
|---|---|---|---|---|---|
| `{2, 4, 6}` with 0 samples | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | Pass |
| Empty weights with 2 samples | 0 / 2 | 0 / 1 | 0 / 2 | 0 / 1 | Pass |

Why does the saved total stay valid for this call? The weights are passed by `const&` and nothing changes them during the loop, so the total is an invariant — every sample would get the same 12, so working it out once gives the same answer.  
For the four-sample run, copy `Repeated calls` and `Cached calls` from your output. Subtract cached calls from repeated calls. How many helper calls did you avoid for the same score? Repeated calls 4 − cached calls 1 = 3 calls avoided, with the same score of 48.  
For a possible elapsed-time follow-up, complete both lines. You do not need to run a benchmark for the core lab.

- I would time **the `repeatedScore()` and `cachedScore()` calls on their own**, in milliseconds, with console printing outside the timed section.
- I would use the same weights **{2, 4, 6}**, sample count **4** and number of repetitions **(e.g. 1,000,000 calls)** for both versions in the same Release build. I would compare the median (middle) time for each version across several runs.

## 07 Verify and save your work

- [x] The project builds in Debug / x64 with the Stage 01 settings and all five files.
- [x] I checked the construction and destruction order and the three ownership examples.
- [x] I used smart-pointer cleanup and never dereferenced an empty owner or an expired borrowed address.
- [x] Repeated and cached scoring agree in the required cases.
- [x] The cached version calls the helper exactly once for a positive sample count and zero times otherwise.
- [x] The final output has the lab heading and four sections in order. The temporary Bot 5 block is gone and the scoring inputs have been restored.
- [x] I saved the editable solution, project files, source and evidence.

Final output:

```text
Sentry ownership lab

Exclusive ownership
+ Bot 7
First empty: true
Same bot: true
Squad bot: 7
- Bot 7

Shared ownership
+ Bot 20
Owners after HUD: 2
Owners after reset: 1
HUD bot: 20
- Bot 20

Weak partner
+ Bot 31
+ Bot 32
Partner before reset: 32
- Bot 32
Partner after reset: -1
- Bot 31

Cache check
Repeated score: 48
Cached score: 48
Repeated calls: 4
Cached calls: 1
Same result: true
```

Does the final console output match the lab? Yes  
Remaining difference, if any: None  
One class or ownership idea I can explain in my own words: With RAII, cleanup is tied to the owner's lifetime: a `unique_ptr` deletes its object when it's destroyed or cleared, a group of `shared_ptr`s deletes it when the last one goes, and a `weak_ptr` can only watch — so I never need to write `delete` myself.

## Optional extension Clone an ability

Attempted / not attempted: Not attempted  
Original and clone powers before and after changing only the clone to 15: Not attempted  
Result of the live-address comparison: Not attempted  
Where did you call `clone()` through the base interface, and how did the checked cast establish the clone’s derived type? Not attempted  
Temporary output removed and core transcript rechecked: Not attempted

## Optional extension Profile the scoring workload

Attempted / not attempted: Not attempted  
Build configuration, version of the ProfileProbe candidate and command arguments: Not attempted  
One profiler function row, CPU value and unit: Not attempted  
One limitation of the capture or workload: Not attempted
