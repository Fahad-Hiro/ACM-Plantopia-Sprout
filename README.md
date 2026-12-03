# Rotating Sprout Workshop

A web page where students pick 1 of 4 servo patterns and upload it to an ESP32-C3 Super Mini from the browser.
GitHub compiles the firmware and hosts the page for you.

## What's inside

```
sketches/spin    "Twirl"         - slow spin              (LED blinks 1x)
sketches/sway    "Sway"          - back and forth         (LED blinks 2x)
sketches/pulse   "Dance & Rest"  - speed up, slow, rest   (LED blinks 3x)
sketches/random  "Surprise Me"   - random dance           (LED blinks 4x)
site/            The web page + one manifest per pattern
.github/workflows/build-and-deploy.yml   Compiles the 4 sketches and publishes site/ to GitHub Pages
```

## Wiring

| Servo wire        | ESP32-C3 Super Mini |
|-------------------|---------------------|
| Red (+)           | 5V                  |
| Brown/Black (−)   | GND                 |
| Orange/Yellow (S) | GPIO 4              |

## Setup (one time)

1. Create a new **public** repository on GitHub, e.g. `sprout-workshop`.
2. Upload everything in this folder to it, **including the hidden `.github` folder**.
   - Easiest: on the repo page, click **Add file → Upload files** and drag the contents in.
     If the `.github` folder doesn't upload, create the file manually:
     **Add file → Create new file**, name it `.github/workflows/build-and-deploy.yml`, then paste in the contents.
3. Go to **Settings → Pages**. Under **Build and deployment → Source**, choose **GitHub Actions**.
4. Go to the **Actions** tab. Open "Build firmware and publish site" and click **Run workflow** (or just push any change).
   The first run takes about 5 minutes because it installs the ESP32 toolchain.
5. When it turns green, your page is live at `https://<your-username>.github.io/sprout-workshop/`.

## Test before the workshop

1. Open the link in **Chrome or Edge** on a laptop.
2. Plug in one ESP32-C3. Pick a pattern, click **Connect & Upload**, choose the port, then click **Install**.
3. After it finishes, the LED blinks the pattern number and the servo starts moving.
4. Try all 4 patterns on the same board to make sure switching works.

## Changing a pattern

Edit the `.ino` file on GitHub (pencil icon), commit, and wait for the Action to finish. The site updates on its own.
Each sketch has easy settings at the top, like `SPIN_SPEED`, `SWAY_TIME` and `TOP_SPEED`.

**Servo creeps when it should stop:** cheap 360 servos have a slightly different "stop" point.
Change `int STOP_US = 1500;` to a value between 1480 and 1520 in all 4 sketches.

## Workshop day troubleshooting

- **No port shows up:** hold BOOT, tap RESET, release BOOT, then try again.
- **Port shows up but upload fails:** try a different cable or USB port. Charge-only cables are the most common problem.
- **Uploaded but nothing happens:** press RESET once.
- **Safari, Firefox, iPad or phone:** these won't work. Use Chrome or Edge on a laptop or Chromebook.
- **Windows doesn't recognise the board:** the C3 uses built-in USB and normally needs no driver.
  Try another cable or port first.
