# Mini Golf

A 2D mini golf game in C++ and [raylib](https://www.raylib.com/), built by a team of three.

![Menu and the three holes](docs/screenshots.png)

## Features

- Three holes with walls, obstacles, bumpers, boost pads and sand
- One player, two players taking turns, or a practice course
- Personal bests saved between sessions
- Ball physics run in steps of at most 1/240 second

## Controls

Click the ball, drag back, and release to shoot. Right-click cancels. A fast ball rolls over the cup.

## Build and run

Needs Linux (x86-64), a g++ version with C++23 support, and the X11 and OpenGL libraries. raylib is included in `lib/`.

```bash
make run
```

## Code

| File | Purpose |
| --- | --- |
| `src/GameManager.cpp` | Menus, turns, scoring and saved scores |
| `src/Course.cpp` | Collisions, bumpers, boost pads, sand and drawing |
| `src/CourseLayouts.cpp` | Hole layouts |
| `src/ShotControls.cpp` | Aiming and shot power |
| `src/Ball.cpp` | Ball movement and friction |
| `src/rng.cpp` | Random number helper, from provided starter code |

raylib and raylib-cpp are third-party libraries under the zlib license.
