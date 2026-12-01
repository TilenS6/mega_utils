# 🥊 **MEGA_UTILS – THE UNDISPUTED CHAMPION OF UTILITY LIBRARIES!** 🥊  

**LADIES AND GENTLEMEN... BOYS AND GIRLS... CODERS AND COMMAND-LINE WARRIORS!**  
🚀 **WELCOME TO THE MAIN EVENT!** 🚀  
Tonight, in the BLUE CORNER, we have **messy, unorganized utility libraries...** 👎  
AND IN THE RED CORNER, WE HAVE... **THE UNSTOPPABLE, UNBEATABLE, UNBREAKABLE...**  

# 💥💥 **MEEEEGAAA_UTILSSS!!!** 💥💥  

## 🎤 **WHAT IS THIS POWERHOUSE?**  
MEGA_UTILS is **not just a utility collection... IT'S A REVOLUTION!**  
🥋 **FAST!** 💨  
💪 **LIGHTWEIGHT!** 🏋️  
🔥 **EASY TO USE!** 🤩  

A **single folder** packed with **punchy, high-impact utilities** for all your projects!  
No crazy build systems, no Makefiles - just **raw power at your fingertips!**  

## 💣 **FEATURES THAT HIT HARDER THAN A FREIGHT TRAIN!**  
✅ **Plug & Play:** Drop it in your project and GO! No setup!  
✅ **Header Files of Doom:** `all_utils.h`, `sdl2_utils.h`, and more - USE ONLY WHAT YOU NEED!  
✅ **Synced Across Projects:** One submodule to **rule them all, update them all, and sync them all!**  
✅ **No Bloat, No Nonsense:** Just `.h` and `.cpp` files. Clean, mean, and ready to roll!  

## ⚔️ **HOW TO USE?** **(EASY LIKE A CLEAN RIGHT HOOK 🥊💥)**  

❗ **Step 0:** Make sure you have ***SDL2***, ***SDL2 image***, ***SDL2 tff***, ***SDL2 mixer*** and ***nlohmann json*** (sprite.h) packages installed if you want to use them! Don't forget to use standard ***C++20*** (semaphores, used in work_queue.hpp)

💾 **Step 1:** Clone this champion into your project include folder like a pro:  
```sh
git submodule add https://github.com/TilenS6/mega_utils.git include/mega_utils
git submodule update --init --recursive
```

⚡ **Step 2:** Include what you need and UNLEASH THE POWER!  
```cpp
#include "mega_utils/utils_all.h"  // EVERYTHING!!!
```

🔗 **Step 3:** Link used SDL2 packages
```bash
"-lSDL2main",
"-lSDL2",
"-lSDL2_image",
"-lSDL2_ttf",
"-lSDL2_mixer",
```

💥 **Step 4:** **DESTROY BUGS, CONQUER PROJECTS, AND BECOME A CODING LEGEND!**  

## 🏆 **UPDATING? STAY SHARP, STAY FRESH!**  
To update MEGA_UTILS in your project and stay ahead of the game:  
```sh
git submodule update --remote --merge
```
BOOM. You're always running the latest and the greatest!  

## 🎤 **FINAL WORDS FROM THE CHAMPION...**  
**"CODE FAST. CODE STRONG. CODE MEGA."** 🥇  
**"NO MAKEFILES. NO COMPROMISES. JUST PURE POWER."** 💥  

🔔 **THE BELL HAS RUNG. THE FIGHT HAS BEGUN.**  
👊 **IT’S TIME TO CODE LIKE A CHAMPION!**  

## **❗ COORDINATE SYSTEM CHANGE (3rd April 2026)**
Heads up, champs 🔔! As of this day the **coordinate origin switched** from (0,0) at the bottom-left to **(0,0) at the top-left**  matching SDL2's convention. If your project still expects the old system, enable backward compatibility **BEFORE** including the headers:

```cpp
#define LEGACY_COORDINATE_SYSTEM
```

# TODOs
- Cross-platform network wrapper (boost.asio)
- Document everything 😭
