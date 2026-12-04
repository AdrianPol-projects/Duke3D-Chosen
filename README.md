# Duke3D Chosen

Duke Nukem 3D with **online lobbies without port forwarding**, a **LAN game finder**, a **live game dashboard** and **touch controls**, for **Windows, Linux (PC and ARM), macOS, Android, iPad/iPhone and web browsers**. It is [EDuke32](https://www.eduke32.com/) (the version in [NBlood](https://github.com/nukeykt/NBlood)) with the multiplayer and platform work from [NotBlood Chosen](https://github.com/AdrianPol-projects/NotBlood-Chosen). Every player in a network game needs the same version; all platforms of one version play together.

**Downloads:** [releases](https://github.com/AdrianPol-projects/Duke3D-Chosen/releases). Web browsers (no install): every Duke3D Chosen server serves the game at `/play/` ([how it works](platform/Web/README.md)).

Unzip, put your `DUKE3D.GRP` next to the game and start it. Any Duke Nukem 3D works: Atomic Edition, 20th Anniversary World Tour or Megaton Edition (GOG, Steam), the CD, or the free shareware version. The game files are not included.

**What Duke3D Chosen adds to EDuke32**
* **MULTIPLAYER** in the main menu:
  * **PLAY WITH BOTS**: up to 7 computer players (4 difficulties) in DukeMatch, Team DukeMatch or co-op, offline.
  * **Match types** (bot matches and hosted games, *Match* in the game options; bots play them all):
    * **DukeMatch** and **Team DukeMatch**, **co-op**.
    * **Gun Game**: every kill gives the next weapon; a kill with the boot wins.
    * **King of the Hill**: a point a second for holding the hill alone (teams: your team); 60 win.
    * **Last Man Standing**: 3 lives each; the last one left wins (Team DukeMatch: the last team).
    * **Juggernaut**: one player has 300 health and is bigger; who kills them becomes it; 10 points win.
    * **Capture the Flag** (teams): bring the other team's key card home while yours is there; 3 captures win.
    * **Hide and Seek**: hiders look like the level's decorations and can't shoot; the seekers come after 15 seconds; whoever is found seeks.
    * **Survival** (co-op): waves of monsters, bigger every time; 3 lives each, back with every wave.
    * **Mutators** (*Mutator* next to *Match* / *Mode*): **Low Gravity** (players, grenades, gibs and
      monsters), **Vampire** (every kill heals 25, up to twice the normal health), **One-Hit Kills**
      (any hit by another player kills). Command line: `-bot-mutator 1-3`.
    * A line at the top of the screen shows how the match goes. In network games the host runs the match and everybody sees it.
  * **Bots in network games**: a host's game options have *Bots* and *Bot Skill*; the host plays the bots, so LAN games, online lobbies (public or with the server key) can mix people and bots. Everybody sees them as players, the lobby list counts them, and they show on the website's live view. A player who wants into a full game takes a bot's place. Command line: `-host-bots N` with `-online-host`.
  * **HOST LAN GAME**: pick the game type (DukeMatch, co-op, ...), episode, level and monsters, and play. Others can join at any time while you play.
  * **FIND LAN GAMES**: lists the games on your network; pick one to join. **JOIN BY ADDRESS** for anything else.
  * **ONLINE**: enter your server's address and key, then **HOST A LOBBY** or **FIND LOBBIES**. No port forwarding: the game traffic goes through a relay server: the public one, duke3d.pi-mole.com (leave SERVER empty), or your own ([SERVER.md](SERVER.md)). Lobbies can have a password.
  * **LEAVE GAME**, and QUIT TO TITLE now works in network games.
* **MODS** in the main menu: the mods in the `mods` folder (folders, .zip, .grp, .pk3), loaded at the next start.
* **Co-op saves in network games**: the host's SAVE GAME saves everybody's gear; *Co-op: Continue Save* in the host's game options starts the level again and gives it back (by player name, also to players who join later).
* **Saved games with bots** (co-op, bot matches) load with their bots.
* **Live dashboard** in the browser: lobbies, players' health, armor, weapons, keys, a live level map and an event list.
* **Network game fix:** in EDuke32's current network code the clients never got the level (`Waiting for server` forever). Fixed, so LAN and online games work.
* **Touch devices** (Android, iPad, phones and tablets in the browser): on-screen stick, finger look, fire/jump/duck/use buttons, a weapon picker, gyro aiming, a layout editor; the buttons hide while a controller is connected.
* **Web version**: the whole game in Safari, Chrome, Edge or Firefox, installable as an app that works offline; your files stay in the browser.
* **macOS** app for Apple Silicon and Intel, **Android** keeps everything in the `Duke3D` folder of the main storage, **iPad** in Files > On My iPad > Duke3D Chosen.

Building: `.github/workflows/release.yml` (all platforms), `platform/Android`, `platform/iOS`, `platform/Web`; on Linux `make duke3d`. The relay server is NotBlood Chosen's `server/` with `SITE=duke3d` ([SERVER.md](SERVER.md)); the public one is duke3d.pi-mole.com.

## Public online lobbies

Anybody can play online, with no account, no key and no port forwarding: the public server
**[duke3d.pi-mole.com](https://duke3d.pi-mole.com/)** keeps a list of lobbies that everyone sees and can join. Desktop, Android and browser
players play together (everybody needs the same version).

- **Host a lobby:** MULTIPLAYER › **ONLINE** › HOST A LOBBY (*Join During Game* is on the same page; bots and the match type are in
  the game options). In a web browser: open **https://duke3d.pi-mole.com/play/**, pick your game files once
  (they stay in the browser), then host the same way.
- **Join a lobby:** MULTIPLAYER › ONLINE › FIND LOBBIES, then pick one (command line: `-online-join "name"`). Or open **https://duke3d.pi-mole.com/**, the live page with every lobby, and click
  **Join in browser** under one: the game starts in the browser and goes straight into that lobby.
- **Lobby settings** (the host):
  - **Password** (optional): makes the lobby private: only players who type the same password get in.
  - **Join during game:** *anybody* can join the running game, *the host lets them in* (each player waits until
    you answer: the game shows *... wants to join*, **Y** lets them in, **N** says no), or *locked* (nobody new gets in).
- **Limits:** the server is a small Raspberry Pi, so it runs at most **4 public lobbies of this game at once**
  (and a limited number of players). When they are all taken, a new lobby says the server is busy: try again later.
  Whoever has the server's **key** (ONLINE › *KEY*) can always host and connect, even when the public slots are full.


## Acknowledgments

EDuke32 by the EDuke32 team (Richard "TerminX" Gobeille, Evan "Hendricks266" Ramos and many others), NBlood by nukeykt and contributors, NotBlood by clipmove, the Build engine by Ken Silverman, Duke Nukem 3D by 3D Realms. See [AUTHORS.md](AUTHORS.md). Duke Nukem 3D is a trademark of its owners; this project contains no game data.

GPL 2 (game code) and the Build license (engine), see `package/common`.
