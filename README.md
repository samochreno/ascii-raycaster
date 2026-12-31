# ASCII Raycaster

A first-person 3D maze in the Windows console, drawn entirely with characters. Close walls are dense `$@B%`, far ones fade into dots.

![Walking through the maze](docs/media/preview.webp)

**C++20 · Windows console · January–February 2022** · [Download for Windows](../../releases/tag/windows-build)

## About

There is no graphics library here. The program shoots 100 rays from the player, one per degree of view. For each ray it works out how far away the nearest wall is, then prints a column of characters: the closer the wall, the taller the column and the heavier the character. The result is a 120×50 block of text, redrawn many times a second.

| | |
|---|---|
| ![A corridor](docs/media/corridor.jpg) | ![A corner](docs/media/corner.jpg) |
| Looking into a room | A wall fading into the distance |

## Controls

| Input | Action |
|---|---|
| <kbd>W</kbd> / <kbd>S</kbd> | Walk forwards or backwards |
| <kbd>A</kbd> / <kbd>D</kbd> | Turn |

Make the console at least 120 columns by 51 rows, or the picture will wrap. Walls don't stop you yet, so you can walk through them.

## Video

[Walking the maze](docs/videos/maze-walk.mp4) (0:41). GitHub can't play larger videos in the browser. Open the file and choose **View raw** to download it.

## Code worth a look

- [`Game.cpp`](3DProjection/Game.cpp#L84-L133): the whole renderer. One ray per degree, then distance becomes wall height and brightness.
- [`Physics2D.cpp`](3DProjection/Physics2D.cpp#L12-L40): how a ray finds a wall. It takes half-unit steps until it is inside one, then backs out in small steps to get a more exact distance.
- [`Map.cpp`](3DProjection/Map.cpp#L12-L45): the maze is a drawing made of `X`s. Edit it and rebuild to get a new level.
- [`Constants.cpp`](3DProjection/Constants.cpp#L8): the brightness scale, from `$` to an almost empty `.`.

<details>
<summary><b>How it fits together</b></summary>

```mermaid
flowchart LR
    Map["Map: X characters"] -->|wall rectangles| Physics["Physics2D: ray against walls"]
    Keys["Input thread: keyboard"] --> Player["Player: position and rotation"]
    Player -->|100 rays| Physics
    Physics -->|distance per ray| Buffer["120×50 character buffer"]
    Buffer --> Console
```

</details>

**Two quirks.** The screen is 120 columns wide but there are only 100 rays, so every sixth column stays empty: those are the thin vertical gaps. The "fisheye fix" also gives degrees to a cosine that expects radians, and its result is barely used, so flat walls still bend a little.

## Build it

Open `3DProjection.sln` in Visual Studio 2022 with the C++ workload, choose **Release / x64** and run.

---

[How this repository was put together](docs/HISTORY.md)
