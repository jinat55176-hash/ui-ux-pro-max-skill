# EXA-01 — Open World Explorer

A self-contained browser game in a single `index.html` (no dependencies, no build step).
You are **EXA-01**, a little explorer bot in a huge open world (3600×2600) of forests,
lakes, roads and villages. Collect energy cores to level up while guardian drones hunt you.

## Play

Open `index.html` in any browser, or serve the folder:

```bash
python3 -m http.server 8000 --bind 0.0.0.0   # then visit http://localhost:8000
```

## Controls

| Action | Keyboard | Touch |
|---|---|---|
| Move | `W A S D` / arrow keys | Left thumb joystick (appears where you touch) |
| Dash (invincible burst) | `Shift` | **DASH** button |
| Pulse blast | `Space` / `J` (auto-aims nearest drone) | **PULSE** button |
| Pause / resume | `P` or `Esc` | Pause icon (top right) |
| Mute | `M` | Speaker icon |
| Start / restart | `Enter` (and `R` on game over) | Tap the big button |

## Score & levels

- **Core:** 100 pts · **Drone:** 150–450 pts by type · **Level-up bonus:** 250 × level.
- Chain pickups/kills within 4 s to build a combo multiplier (up to ×5).
- Each level needs more cores (8, 12, 16, …), has fewer cores on the map,
  and the drones get **more numerous, faster and tougher** — plus new types unlock:
  Fast *Skitters* (L2), *Tanks* (L4), ranged *Spitters* (L5).
- The world's light shifts every level (meadows → golden hour → night ops → …).
- Hearts (+32 hull) and shield bubbles drop from drones and spawn in the wild.
- Best score persists in `localStorage`.

## World aids

- Live **minimap** (top right): you, cores (gold), drones (red), pickups.
- A gold **edge arrow** points to your nearest core with its distance.
- Lakes wade slowly; trees, rocks and houses block movement; houses also block shots.

## Tech notes

Canvas 2D · pre-rendered 3600×2600 ground · seeded world generation · synthesised
WebAudio SFX (no assets) · `prefers-reduced-motion` respected · DPR-aware rendering.
