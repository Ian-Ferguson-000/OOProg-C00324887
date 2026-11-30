# Sentry ownership and cache console evidence

**Chapters 4–5 · Practical lab 02**

Name or student identifier:  
Date (YYYY-MM-DD):  
Visual Studio version:  
Project or repository location:

Predict before running each relevant stage or reading its expected result. Record actual output and a short explanation. Use the console checks in the lab. Mark checks you could not run and give the reason.

## 01 Set up SmartSentryLab

Project name:

- [ ] `Main.cpp`
- [ ] `Bot.h`
- [ ] `Bot.cpp`
- [ ] `Score.h`
- [ ] `Score.cpp`
- [ ] v145, C++17, `/W4`, `/EHsc`, precompiled headers disabled, Debug / x64

Did the first build succeed?  
If you had to fix something, what changed?

Actual first console output:

```text

```

## 02 Define a bot and trace its lifetime

Predict the three Bot 5 lines that should follow the lab heading.

```text

```

Actual three lines:

```text

```

What triggers the destructor for the local `bot`?  
Did you remove the temporary block before Stage 03?

## 03 Move a unique owner

Predict before running:

- Will `first` be empty after the move?
- Does `second.get()` still give the address saved in `borrowed`?
- What will `squad[0]->id()` report?
- Which operation destroys Bot 7?
- How many construction and destruction messages will appear?

Actual output for `Exclusive ownership`:

```text

```

| Checkpoint | Which handle owns Bot 7? | Can the borrowed address still be used? |
|---|---|---|
| Factory result assigned to first | | |
| Owner moved into second | | |
| Owner moved into squad | | |
| Vector cleared | | |

Why does the borrowed pointer carry no ownership?  
Which operation makes its old address unusable, and why?

## 04 Share a bot with the HUD

Predict the strong owner count after making `hud` and after resetting `world`. Also predict which reset prints the destructor line.

Actual output for `Shared ownership`:

```text

```

Why does Bot 20 survive `world.reset()`? What ends its lifetime?  
On paper, what would go wrong if another independent `shared_ptr<Bot>` were constructed from `world.get()`?

## 05 Observe a partner with a weak pointer

Predict the IDs that Bot 31 reports before and after the last strong owner of Bot 32 resets. Does the weak link keep Bot 32 alive?

Actual output for `Weak partner`:

```text

```

What does `lock()` return after Bot 32 is destroyed?  
On paper, why would two strong partner links keep both bots alive?

## 06 Cache a total within one call

Predict the scores and helper calls with weights `{2, 4, 6}` and four samples. First add the weights once. Use that total for each sample to predict the score, then count how many times each version calls the helper.

| Prediction | Repeated version | Cached version |
|---|---|---|
| Final score | | |
| Helper calls | | |

Actual output for `Cache check`:

```text

```

Start with two zeroed counters for each boundary case. Copy the two score and two call lines into the matching row. Restore the four-sample input after the two checks.

| Input | Expected repeated score / calls | Expected cached score / calls | Observed repeated score / calls | Observed cached score / calls | Pass / fail / not run |
|---|---|---|---|---|---|
| `{2, 4, 6}` with 0 samples | 0 / 0 | 0 / 0 | | | |
| Empty weights with 2 samples | 0 / 2 | 0 / 1 | | | |

Why does the saved total stay valid for this call?  
For the four-sample run, copy `Repeated calls` and `Cached calls` from your output. Subtract cached calls from repeated calls. How many helper calls did you avoid for the same score?  
For a possible elapsed-time follow-up, complete both lines. You do not need to run a benchmark for the core lab.

- I would time ___, in milliseconds, with console printing outside the timed section.
- I would use the same weights ___, sample count ___ and number of repetitions ___ for both versions in the same Release build. I would compare the median (middle) time for each version across several runs.

## 07 Verify and save your work

- [ ] The project builds in Debug / x64 with the Stage 01 settings and all five files.
- [ ] I checked the construction and destruction order and the three ownership examples.
- [ ] I used smart-pointer cleanup and never dereferenced an empty owner or an expired borrowed address.
- [ ] Repeated and cached scoring agree in the required cases.
- [ ] The cached version calls the helper exactly once for a positive sample count and zero times otherwise.
- [ ] The final output has the lab heading and four sections in order. The temporary Bot 5 block is gone and the scoring inputs have been restored.
- [ ] I saved the editable solution, project files, source and evidence.

Does the final console output match the lab?  
Remaining difference, if any:  
One class or ownership idea I can explain in my own words:

## Optional extension Clone an ability

Attempted / not attempted:  
Original and clone powers before and after changing only the clone to 15:  
Result of the live-address comparison:  
Where did you call `clone()` through the base interface, and how did the checked cast establish the clone’s derived type?  
Temporary output removed and core transcript rechecked:

## Optional extension Profile the scoring workload

Attempted / not attempted:  
Build configuration, version of the ProfileProbe candidate and command arguments:  
One profiler function row, CPU value and unit:  
One limitation of the capture or workload:

