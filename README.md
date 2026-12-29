# Recover screensaver

A screen that is dark at night and still gives its pixels something to do. In standby the backlight is off, and behind
it the glass shows random colors, pixel by pixel. A new pattern comes every 15 minutes, against image retention.

## Set up

1. Add the plugin to a screen in Tessera. The screen builds once. After that the plugin is there, but not in use yet:
   nothing shows on the screen, and the Plugins page has no settings for it.
2. In Tessera on your computer, open the screen's **Screen settings** tab and turn on **Auto standby**.
3. Set **Standby brightness** and **Night brightness** to **5 %**, the lowest step above 0. At 0 Tessera shows no
   screensaver at all. The plugin switches the light off itself, so the screen is dark all the same.
4. Under **Screensaver** turn on **Show in standby**. Only then the list and its button appear.
5. Below the list choose **Add from plugins** and then **Recover screensaver**. Its settings open.
6. Drag it to the top of the list, or turn the other steps off: the first step that has something to show wins.

To see that it works, turn **Backlight off** off for a moment: in standby the pattern shows dimly.

| Setting | What it does |
|---|---|
| New pattern every (minutes) | 1 to 240, 15 to start with. Every second pattern is the exact opposite of the one before. |
| Backlight off | Turn it off to see the pattern at the standby brightness, for a check. |

## Good to know

- A touch wakes the screen as always. The light comes back about 0.15 seconds later, once the page is drawn, so the
  pattern does not flash.
- The screen keeps working while it is dark. It saves the power of the backlight, not the rest that a standby
  brightness of 0 saves.
- It is meant for LCD screens with a backlight, against images that linger. It cannot repair a worn panel.
- It does not fit e-paper screens, nor the Waveshare 4.3, 5 and 7-inch, which never go dark.

## Tested on

Tested on a real screen: Guition 4-inch (480 x 480). The backlight is completely off in standby. A touch wakes the screen at its normal brightness.

## Problems

Open an issue in this repository, with your screen model and the plugin's version.
