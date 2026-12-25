# Starshift

A 2D arcade space shooter in C++, inspired by Asteroids. Clear three levels of rocks, turrets and homing missile launchers, then beat the boss.

I first made it for a university games programming module, on top of a DirectX 9 engine provided by the course. I have since come back to fix its bugs, tidy the code and add tests.

![Starshift gameplay: the player dodges rocks, uses phase shift and destroys a turret](docs/starshift.gif)

## Highlights

- **Phase shift:** turn invulnerable for two seconds to slip through danger, then wait for it to recharge.
- **Missiles you can turn against the enemy:** they home in on you, but also destroy rocks and damage other enemies, including the ship that fired them.
- **Three enemy types:** turrets, missile launchers and a boss that uses both weapons.
- **Rocks that split** into smaller pieces, plus rapid fire and extra life pickups.
- **Mouse or keyboard aiming**, switchable from the main menu or the pause menu.

## Controls

| Action | Key |
|---|---|
| Move | W, A, S, D |
| Aim and shoot (mouse) | Move the mouse, left click |
| Aim and shoot (keyboard) | Left and right arrows, R |
| Phase shift | Left Shift |
| Pause or resume | Escape |
| Menus | Up and down arrows, then Enter or Space |
| God mode, for testing (debug builds only) | F1 |

## What I built

The provided "Shell engine", by Chris Rook, handles the window, drawing, sound, input, timing, vectors and collision shapes. It is about 7,400 lines, and it is not my work.

The game on top of it is mine, about 1,700 lines. Good places to start reading:

| File | What it does |
|---|---|
| [ObjectManager.cpp](ObjectManager.cpp) | Owns every game object, and runs updates, drawing, collisions and messages |
| [LevelManager.cpp](LevelManager.cpp) | Levels, spawning, lives, score and screen shake |
| [EnemyShip.cpp](EnemyShip.cpp) | The three enemy types |
| [Missile.cpp](Missile.cpp) | Homing missiles |
| [spaceship.cpp](spaceship.cpp) | Player movement, aiming, shooting and phase shift |
| [AngleUtils.h](AngleUtils.h) | Angle maths shared by the player, enemies and missiles |

`gamecode.cpp` is a mix: the course supplied the outline, and I added the game to it.

### How it fits together

Objects report events by sending messages. When a rock is destroyed it sends `ROCK_DESTROYED`, and `LevelManager` adds the score, so the rock does not need to know that scoring exists.

## What I improved when I came back

- **Clear ownership:** objects were created with `new` and deleted by hand, and closing the game during a level leaked them. `ObjectManager` now owns them through `std::unique_ptr` ([commit](https://github.com/willdevstuff/cpp-game-engine-project/commit/aa5b305)).
- **Same speed on any machine:** cooldowns, explosions and screen shake counted frames, so they ran faster at higher frame rates. They now use elapsed time ([commit](https://github.com/willdevstuff/cpp-game-engine-project/commit/cbd4013)).
- **Correct turning:** a full turn was typed as 6.242 instead of 2π (about 6.283). The angle code is now shared and has unit tests ([commit](https://github.com/willdevstuff/cpp-game-engine-project/commit/ceaa71d)).
- **Less repetition:** the function that sets up each level went from 105 lines to 27 by moving the spawning code into helpers ([commit](https://github.com/willdevstuff/cpp-game-engine-project/commit/8f66dba)).

## Build and run

You need Windows, Visual Studio with the "Desktop development with C++" workload (the project uses toolset v145), and the [DirectX End-User Runtime](https://www.microsoft.com/en-us/download/details.aspx?id=35).

1. Open `Starshift.sln`.
2. Set the configuration to **Debug** and **x86**. The other configurations are not set up.
3. Press F5.

If the build cannot find `d3dx9.h`, it is set to x64 instead of x86.

### Tests

Run `tests\run_tests.bat`. It builds and runs nine checks on the angle maths, such as wrapping past a full turn and stopping on the target. These are the only automated tests so far, but I plan to create more going forward.

## Known limitations and next steps

- **Collisions check every pair of objects**, which gets slow with hundreds of them. I plan to measure this, then add a spatial grid.
- **Messages go to fixed receivers.** I would let objects subscribe to the events they need instead.
- **DirectX 9 is old and only runs on Windows.** I plan to move to raylib and replace the provided engine with my own code, which should also allow a version that runs in the browser.
- **The first sound causes a short freeze** while the audio starts up. I will check this again after the raylib move.
- **Assets are placeholders.** I enjoy art and music so I'll make my own stuff to replace the assets.

## Credits

- Shell engine by Chris Rook, provided by my university.
- Many of the spaceship images are by [MillionthVector](http://millionthvector.blogspot.com/).
- The other starting assets came with the engine, and its notes say the sounds are from various free online sources.
