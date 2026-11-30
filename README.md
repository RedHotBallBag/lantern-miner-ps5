<p align="center">
  <img src="sce_sys/icon0.png" width="180" alt="Lantern Miner icon">
</p>

<h1 align="center">Lantern Miner</h1>
<p align="center">A cavern platformer for jailbroken PS5 · <b>Beta v0.11.0</b> (Build 26) · <code>PPSA58001</code></p>

![Title screen](docs/screenshots/01_title.png)

I wanted to make a game like *Manic Miner* and *Jet Set Willy*, as a homage to Matthew Smith. I grew up with those old ZX
Spectrum games and I still love them. So this is a proper old-school one: simple to pick up, hard to master, and the sort
of game that makes you want to rage quit, then have one more go.

It's written in C with Vulkan.

## It's a beta

So far there are **three finished worlds** (thirty caverns, the second flooded and the third frozen) plus **7 extra
caverns** after them. The plan is 50 caverns across five worlds, with wind and fire still to come. I'll keep building it, so let me know if
anything's odd or unfair.

What's new in each version is in the [change log](CHANGELOG.md).

## New in 0.11.0: the Frost Vault

![The new loading picture](docs/screenshots/loading_frost_vault.png)

*The heating has failed.* Ten frozen caverns, 21 to 30, with plenty down there that wasn't there before:

- **Ice** that won't let you stop, **icicles** that chime and then drop, and **melting ledges**
- **Frozen water** that gives way almost at once, and **icy lifts**
- **The Snowman**, who shuts you in a cube of frost, and **the Assistant Manager**, a penguin who slides at you
- **A boiler valve** that thaws the cavern, including things you were standing on
- **Air** that drains faster the deeper you go, and **Grip Boots** at Barnaby's if the ice gets too much
- **Three Classic Caverns** from *Manic Miner*, on the title screen
- **Fixes:** guardians moved off the keys, an unused shield now survives a retry, fairer leaping fish, and a download
  little over half the size

Your save carries over. The [change log](CHANGELOG.md) has the lot.

## What you're in for

Grab all the keys, get to the door and head down to the next cavern. Sounds easy. It isn't.

- **Your air runs out**, and fast. Only the little bottles top it up, and deeper down it drains quicker
- **Mind the drop.** Fall too far and you lose a life
- **Twelve kinds of guardian**, from clockwork beetles to leaping fish, drop spiders and a penguin in a bowler hat
- Ladders, lifts, moving platforms, conveyors, crumbling ledges and brambles
- **World 2 is flooded**: rising tides, rafts that sink if you linger, and a plug you really shouldn't pull
- **World 3 is frozen**: ice, falling icicles, melting ledges, thin ice over deep water, snowmen and a boiler valve
- **Classic Caverns**: three caverns from *Manic Miner*, played the 1983 way
- **Chests are a gamble.** Some are treats, some give you lead boots, muddle your controls, leak your air or set something on you
- **Old Barnaby's shop** every 5th cavern, with new stock each visit and powers you save for the right moment
- **Lives are a luxury.** You get 5, with 2 hearts each, and buying more costs a fortune
- Continues are rare: buy one, find one, or clear a whole world without dying
- Daft room names in the old tradition, like *Pulley Inspector Found in Marmalade*
- Your game saves as you go, and there's a top 10 high score table

Stuck? There's a **How to Play** screen on the title and pause menus, with a key to everything.

![The Pulley House](docs/screenshots/level_09.png)
![Tea With the Mayor's Spare Head](docs/screenshots/level_10.png)
![The guardians](docs/screenshots/02_help_3.png)
![Mrs Nuttall's Sinking Feeling](docs/screenshots/level_12.png)
![Do Not Pull the Archbishop's Plug](docs/screenshots/level_19.png)
![Great Aunt Edna's Glacier](docs/screenshots/level_30.png)
![The Annual Parish Slip-Up](docs/screenshots/level_21.png)
![The shop](docs/screenshots/09_shop.png)

## Classic Caverns

Pick **Classic Caverns** on the title screen to play **Central Cavern**, **The Cold Room** and **The Menagerie** from
*Manic Miner*. You get three lives, one touch costs one, and a jump goes where it's going. They're rebuilt with this
game's own code and artwork, and nothing you do there touches your saved run. The original cavern designs and names
are Matthew Smith's.

![The Menagerie](docs/screenshots/classic_menagerie.png)

## Controls

| Action | Button |
| --- | --- |
| Move | D-pad or left stick |
| Jump | ✕, or any shoulder or trigger (hold to jump higher) |
| Spring Boots / Magnet / Slow | □ / △ / ○ (once you're carrying one) |
| Climb ladders | Up / Down |
| Pause | Options |
| Mute | R3 |
| Menus | ✕ select, ○ back |
| Switch shop shelf or help page | L1 / R1 |
| Leave shop | Options |

## Install

1. Download `LanternMiner-v0.11.0-beta.zip` from **Releases** and unzip it.
2. Copy the `PPSA58001` folder to `/data/homebrew/` on your PS5.
3. Launch it and enjoy (or don't, and throw the pad).

Saves live in `/data/lantern-miner/`.

## Buy me a coffee

If you're enjoying it, or you just want me to hurry up with World 4, you can
[buy me a coffee](https://www.buymeacoffee.com/superfurry). Scan the code or click it.

<a href="https://www.buymeacoffee.com/superfurry"><img src="docs/buy-me-a-coffee.png" width="220" alt="Buy me a coffee QR code"></a>

## Building

You'll need WSL (Ubuntu), the PS5 payload SDK and the PS5 Vulkan toolchain. See `tools/build-title.sh` for where it expects them.

```
wsl -d Ubuntu -- bash tools/build-title.sh
```

After changing the version or the theme tune, run `python tools/make_presentation.py` to remake the home screen art and music.

## Credits

- Made by **RedHotBallBag**
- A homage to **Manic Miner** and **Jet Set Willy** by Matthew Smith. It's a fan game and isn't affiliated with or
  endorsed by their makers
- Fonts: Fraunces, DM Sans and JetBrains Mono (SIL Open Font Licence)
- `stb_image.h`, `stb_truetype.h` and `stb_vorbis.c` by Sean Barrett
- Built on **PS5 Vulkan** by Mihawk-99, the **PS5 payload SDK**, **ps5-native-app-boilerplate** by BlackBearReloaded and
  **Mesa**. Thank you all

## Licence

The code is free software under the [GPL-3.0-or-later](LICENSE), so you can use it, change it and share it on the same
terms. The art, music and name are mine: pass them on with the game, but please don't use them for something else. Full
details are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
