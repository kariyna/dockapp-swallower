# KDE Plasma 6 Dockapp Swallower

![Dockapp Swallower](demo.gif)

A native KDE Plasma 6 widget that swallows classic X11 WindowMaker dockapps directly into your taskbar.

While modern Plasma panels are built entirely on Qt6/QML and do not natively support raw X11 window embedding, this widget bridges the gap. I find myself continually charmed by WM dockapps and have searched for a way to swallow them into the KDE taskbar to no avail. This does just that. It uses a custom C++ backend to find your target dockapp via XCB/Xlib, wraps it using `QWindow::fromWinId()`, and forces the Plasma QML scene graph to natively host the foreign window inside a 60x60 footprint.

## Features

* **Native Integration:** Uses Qt's `WindowContainer` to prevent Z-ordering or clipping bugs.
* **Modular Configuration:** Run multiple instances. Right-click any widget to configure exactly which X11 `WM_CLASS` it should swallow.
* **Strict 60x60 Footprint:** Sized to hold classic WindowMaker tiles without layout stretching or dead space.

## Dependencies

You need the Qt6 and X11 development headers to compile the C++ backend. Please note that I have only tested this on Arch, but it should work the same regardless.

* **Arch Linux:** `sudo pacman -S cmake extra-cmake-modules base-devel qt6-base qt6-declarative libx11`
* **Ubuntu/Debian:** `sudo apt install cmake extra-cmake-modules build-essential qt6-base-dev qt6-declarative-dev libx11-dev`

## Compilation & Installation

**1. Clone and Build the Backend**
```bash
git clone [https://github.com/YOUR_USERNAME/dockapp-swallower.git](https://github.com/YOUR_USERNAME/dockapp-swallower.git)
cd dockapp-swallower
mkdir build && cd build

cmake -DCMAKE_INSTALL_PREFIX=/usr ..
make
sudo make install
```

**2. Install the Plasmoid Frontend**
```bash
# Install the widget into your local Plasma environment
kpackagetool6 --type Plasma/Applet --install ../package/
```

**3. Restart the Plasma Shell**

Because a new Qt C++ plugin was installed, you must restart the shell for the QML engine to discover it.
```bash
systemctl --user restart plasma-plasmashell.service
```

## Usage

1. Launch your favorite dockapps (e.g.,` wmclock &`, etc) so they are floating on your X11 desktop.
2. Enter Plasma's **Edit Mode** and drag the **Dockapp Swallower** widget onto your panel.
3. Right-click the widget -> **Configure Dockapp Swallower...**
4. Type the exact X11 class of your dockapp (use `xprop | grep WM_CLASS` to find it).
5. It will instantly pull the dockapp off your screen and lock it into the panel.
6. (Optional) Create an autostart script to make your dockapps run on boot.

## Previous Method

Before being able to swallow the dockapps into the taskbar, I used KDE's **Window Rules** to place the little programs over the taskbar. If you're interested in the settings I used:

![Window Rules](windowrules.png)
