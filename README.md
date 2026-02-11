# Conway's Game of Life

This is a small project I built to learn more about **C** and working with graphics. It’s a basic implementation of Conway's Game of Life.

---

![Game Preview](GamePreview.png)

---

I used **C** for the logic and **SDL2** (along with SDL2_ttf) to handle the window, the grid, and text rendering.

---

### How to get it running

You'll need to have the **SDL2 libraries** on your computer to compile this.

* **MacOS**: `brew install sdl2 sdl2_ttf sdl2_image`
* **Linux (Ubuntu/Debian)**: `sudo apt-get install libsdl2-dev libsdl2-ttf-dev libsdl2-image-dev`

---

### To build and start:

1. Make sure **dogicabold.ttf** is in the same folder as the code.
2. Run `make` in your terminal.
3. Launch it with `./gof`.

---

### How it works:

* **Space / Any Key**: Pauses the game.
* **Mouse Click**: While paused, you can click on the squares to draw your own shapes or patterns.
